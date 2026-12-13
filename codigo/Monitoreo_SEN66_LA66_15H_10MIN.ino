/*
  Proyecto SEN66 - UNSA
  Arduino Mega 2560 + SEN66 + LCD 20x4 + DS3231 + microSD + Dragino LA66

  - Lee PM2.5, temperatura y humedad cada ~1 s.
  - Guarda cada lectura (valida o no) en PM25SEG.CSV.
  - Calcula los promedios de cada minuto del DS3231 y los guarda
    en PM25MIN.CSV, incluyendo el numero de muestras validas.
  - Calcula promedios por ventanas de 10 minutos desde el encendido y envia 1 paquete LoRaWAN (11 bytes).
  - No bloquea el envio esperando la respuesta a AT+NJS=?;
    el LA66 comprueba su propia sesion y responde por UART.
  - Mantiene la presentacion original en la LCD.

  IMPORTANTE: LA66 AU915 registrado en TTN. Configurar el gateway y
  plan regional compatibles y respetar la normativa aplicable.
  No modifica las claves OTAA ni los canales del LA66.
*/

#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <math.h>
#include <SoftwareSerial.h>
#include <SensirionI2cSen66.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>
#include <string.h>

// ------------------ HARDWARE ------------------
LiquidCrystal_I2C lcd(0x27, 20, 4);
SensirionI2cSen66 sen66;
RTC_DS3231 rtc;
SoftwareSerial LA66(10, 11);   // RX = D10, TX = D11 (jumpers del Shield)

const uint8_t PIN_CS_SD = 49;
const char ARCH_SEG[] = "PM25SEG.CSV";
const char ARCH_MIN[] = "PM25MIN.CSV";
const char ARCH_PDR[] = "LORA_TX.CSV";
const char ARCH_UART[] = "UART.CSV";
const char ARCH_RUN[] = "RUN.CSV";
const bool ACTIVAR_ENVIO_LORAWAN = true;

// ------------------ TIEMPOS ------------------
const unsigned long PERIODO_LECTURA = 1000UL;
const unsigned long PERIODO_LCD = 1000UL;
const unsigned long CAMBIO_PANTALLA = 4000UL;

// CONFIGURACION DEL MONITOREO: 15 horas y un uplink cada 10 minutos.
// El cronometro comienza al terminar la inicializacion al encender el equipo.
const uint8_t INTERVALO_ENVIO_MINUTOS = 10;
const unsigned long DURACION_PRUEBA_MINUTOS = 900UL; // 15 horas
const unsigned long PERIODO_ENVIO_MS = (unsigned long)INTERVALO_ENVIO_MINUTOS * 60000UL;
unsigned long inicioMonitoreoMs = 0;
unsigned long marcaVentanaEnvioMs = 0;
uint32_t inicioRTC = 0;
uint32_t finRTC = 0;
bool esperandoInicio = true;
bool monitoreoFinalizado = false;


unsigned long marcaLectura = 0;
unsigned long marcaLCD = 0;
unsigned long marcaCambio = 0;
uint8_t pantalla = 0; // 0=mediciones, 1=integrantes, 2=reloj

// ------------------ MEDICIONES ------------------
float pm25 = NAN;
float temperatura = NAN;
float humedad = NAN;
bool sensorOK = false;
bool rtcOK = false;
bool sdOK = false;
bool datosValidos = false;
char errorMessage[64];

// Acumulador por minuto del DS3231.
uint32_t minutoActual = 0;
bool minutoInicializado = false;
float sumaPm = 0.0f;
float sumaT = 0.0f;
float sumaH = 0.0f;
uint8_t nValidas = 0;

// Acumuladores de cada ventana exacta de transmision desde el encendido.
float sumaPmVentanaTX = 0.0f;
float sumaTVentanaTX = 0.0f;
float sumaHVentanaTX = 0.0f;
uint16_t muestrasVentanaTX = 0;
uint8_t minutosValidosVentanaTX = 0;

// ------------------ ESTADO LA66 ------------------
bool unido = false;
bool necesitaJoin = false;
unsigned long proximoJoin = 0;
unsigned long radioOcupadaHasta = 0;

char lineaLA66[120];
uint8_t posLineaLA66 = 0;
bool paquetePendiente = false;
char payloadPendiente[23]; // 11 bytes: datos originales + ID de ventana
uint32_t idPendiente = 0, idActivo = 0;
uint16_t nPendiente = 0, nActivo = 0;
float pmPendiente = 0, pmActivo = 0;
bool txDoneVisto = false, aceptado = false;
bool cierreIniciado = false;
bool guardandoCierreParcial = false;
unsigned long inicioCierre = 0;
void registrarEvento(uint32_t id, uint16_t n, float pm, const char *evento, const char *detalle);

// Estado de un uplink confirmado y consulta posterior del ACK.
enum EstadoRadio { RADIO_IDLE, ESPERANDO_RESPUESTA_ENVIO, ESPERANDO_CONSULTA_CFS, ESPERANDO_RESPUESTA_CFS };
EstadoRadio estadoRadio = RADIO_IDLE;
unsigned long plazoRadio = 0;
uint32_t totalTransmitidos = 0; // comandos aceptados, NO transmisiones verificadas
uint32_t totalACK = 0;          // desde el ultimo encendido
char fechaEnvioPDR[11] = "";
char horaEnvioPDR[9] = "";

// ------------------ UTILIDADES ------------------
void formatearFechaHora(const DateTime &d, char *fecha, char *hora) {
  snprintf(fecha, 11, "%04u-%02u-%02u", d.year(), d.month(), d.day());
  snprintf(hora, 9, "%02u:%02u:%02u", d.hour(), d.minute(), d.second());
}

void limpiarFila(uint8_t fila) {
  lcd.setCursor(0, fila);
  lcd.print("                    "); // 20 espacios
  lcd.setCursor(0, fila);
}

// ------------------ REGISTROS DE TRAZABILIDAD ------------------
void registrarUART(const char *direccion, const char *texto) {
  if (!sdOK || !rtcOK) return;
  DateTime d = rtc.now();
  char fecha[11], hora[9];
  formatearFechaHora(d, fecha, hora);
  File f = SD.open(ARCH_UART, FILE_WRITE);
  if (!f) { sdOK = false; Serial.println(F("ERROR: escritura UART.CSV")); return; }
  f.print(fecha); f.print(','); f.print(hora); f.print(',');
  f.print(millis()); f.print(','); f.print(idActivo); f.print(','); f.print(direccion); f.print(',');
  f.print('"');
  for (const char *q = texto; *q; ++q) { if (*q == '"') f.print('"'); f.print(*q); }
  f.println('"'); f.close();
}

void registrarRUN(const char *evento, const char *detalle) {
  if (!sdOK || !rtcOK) return;
  DateTime d = rtc.now();
  char fecha[11], hora[9];
  formatearFechaHora(d, fecha, hora);
  File f = SD.open(ARCH_RUN, FILE_WRITE);
  if (!f) { sdOK = false; Serial.println(F("ERROR: escritura RUN.CSV")); return; }
  f.print(fecha); f.print(','); f.print(hora); f.print(',');
  f.print(inicioRTC); f.print(','); f.print(finRTC); f.print(',');
  f.print(evento); f.print(','); f.print('"');
  for (const char *q = detalle; *q; ++q) { if (*q == '"') f.print('"'); f.print(*q); }
  f.println('"'); f.close();
}

// ------------------ INICIO RTC ------------------
void iniciarRTC() {
  rtcOK = rtc.begin();
  if (!rtcOK) {
    Serial.println(F("ERROR: RTC DS3231 no detectado"));
    return;
  }
  if (rtc.lostPower()) {
    // Hora aproximada: comprobarla antes de mediciones cientificas.
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    Serial.println(F("AVISO: RTC ajustado con hora de compilacion. VERIFICAR."));
  }
  Serial.println(F("RTC DS3231 OK"));
}

// ------------------ INICIO MICROSD ------------------
bool abrirOCrearCSV(const char *nombre, const char *encabezado) {
  if (SD.exists(nombre)) {
    File previo = SD.open(nombre, FILE_READ);
    if (!previo) return false;
    if (previo.size() > 0) {
      bool coincide = true;
      for (const char *q = encabezado; *q; ++q) {
        if (previo.read() != *q) { coincide = false; break; }
      }
      int c = previo.read();
      previo.close();
      if (!coincide || (c != '\r' && c != '\n')) {
        Serial.println(F("CSV con encabezado incompatible: respaldar y retirar archivo anterior"));
        return false;
      }
    } else previo.close();
  }
  File f = SD.open(nombre, FILE_WRITE);
  if (!f) return false;
  if (f.size() == 0) f.println(encabezado);
  f.close();
  return true;
}

void iniciarSD() {
  pinMode(53, OUTPUT);          // Mega: mantener SPI maestro
  digitalWrite(53, HIGH);
  pinMode(PIN_CS_SD, OUTPUT);
  digitalWrite(PIN_CS_SD, HIGH);
  SPI.begin();
  sdOK = SD.begin(PIN_CS_SD);
  if (!sdOK) {
    Serial.println(F("ERROR: microSD no detectada"));
    return;
  }
  // Intentar crear/verificar TODOS los archivos, sin detenerse si uno falla.
  // Asi el Monitor Serie identifica exactamente cual archivo tiene problemas.
  bool okSEG = abrirOCrearCSV(ARCH_SEG,
      "Fecha,Hora,PM2.5_ug_m3,Temperatura_C,Humedad_pct,Valida");
  bool okMIN = abrirOCrearCSV(ARCH_MIN,
      "Fecha,Minuto,PM2.5_prom_ug_m3,Temperatura_prom_C,Humedad_prom_pct,N_validas");
  bool okPDR = abrirOCrearCSV(ARCH_PDR,
      "Fecha,Hora,ID_Paquete,N_Muestras_Validas,PM25_Promedio,Aceptado,TX_Done,ACK,Estado_TX,Detalle");
  bool okUART = abrirOCrearCSV(ARCH_UART,
      "Fecha,Hora,Millis,ID_Paquete,Direccion,Linea");
  bool okRUN = abrirOCrearCSV(ARCH_RUN,
      "Fecha,Hora,Inicio_RTC,Fin_RTC,Evento,Detalle");

  Serial.print(F("PM25SEG.CSV: ")); Serial.println(okSEG ? F("OK") : F("ERROR"));
  Serial.print(F("PM25MIN.CSV: ")); Serial.println(okMIN ? F("OK") : F("ERROR"));
  Serial.print(F("LORA_TX.CSV: ")); Serial.println(okPDR ? F("OK") : F("ERROR"));
  Serial.print(F("UART.CSV: ")); Serial.println(okUART ? F("OK") : F("ERROR"));
  Serial.print(F("RUN.CSV: ")); Serial.println(okRUN ? F("OK") : F("ERROR"));

  sdOK = okSEG && okMIN && okPDR && okUART && okRUN;
  if (!sdOK) {
    Serial.println(F("ERROR: uno o mas CSV no se pudieron crear/verificar."));
    Serial.println(F("Revise encabezados existentes; respalde y retire archivos incompatibles."));
    return;
  }
  Serial.println(F("microSD OK: los cinco archivos CSV estan listos."));
}

// ------------------ INICIO SEN66 ------------------
void iniciarSensor() {
  sen66.begin(Wire, SEN66_I2C_ADDR_6B);
  int16_t err = sen66.deviceReset();
  if (err) {
    errorToString(err, errorMessage, sizeof(errorMessage));
    Serial.print(F("ERROR RESET SEN66: "));
    Serial.println(errorMessage);
    return;
  }
  delay(1200);
  err = sen66.startContinuousMeasurement();
  if (err) {
    errorToString(err, errorMessage, sizeof(errorMessage));
    Serial.print(F("ERROR INICIO SEN66: "));
    Serial.println(errorMessage);
    return;
  }
  sensorOK = true;
  Serial.println(F("SEN66 iniciado"));
}

// ------------------ REGISTRO POR SEGUNDO ------------------
void guardarSegundo(const DateTime &d) {
  if (!sdOK) return;
  char fecha[11], hora[9];
  formatearFechaHora(d, fecha, hora);
  File f = SD.open(ARCH_SEG, FILE_WRITE);
  if (!f) {
    sdOK = false;
    Serial.println(F("ERROR: escritura PM25SEG.CSV"));
    return;
  }
  f.print(fecha); f.print(','); f.print(hora); f.print(',');
  if (datosValidos) {
    f.print(pm25, 1); f.print(',');
    f.print(temperatura, 2); f.print(',');
    f.print(humedad, 2); f.println(F(",1"));
  } else {
    f.println(F("NA,NA,NA,0"));
  }
  f.close();
}

// ------------------ CODIFICACION LoRaWAN ------------------
void ponerHex16(char *dst, uint16_t valor) {
  const char hex[] = "0123456789ABCDEF";
  dst[0] = hex[(valor >> 12) & 15];
  dst[1] = hex[(valor >> 8) & 15];
  dst[2] = hex[(valor >> 4) & 15];
  dst[3] = hex[valor & 15];
}

void ponerHex8(char *dst, uint8_t valor) {
  const char hex[] = "0123456789ABCDEF";
  dst[0] = hex[(valor >> 4) & 15];
  dst[1] = hex[valor & 15];
}

void crearPayload(float p, float t, float h, uint8_t minutosValidos, uint16_t muestrasValidas) {
  // Payload de 11 bytes: PM2.5 x10, T x10 con signo, HR x10,
  // minutos validos y marca de tiempo de cierre de la ventana.
  uint16_t p10 = (uint16_t)roundf(constrain(p, 0.0f, 6500.0f) * 10.0f);
  int16_t t10 = (int16_t)roundf(constrain(t, -40.0f, 125.0f) * 10.0f);
  uint16_t h10 = (uint16_t)roundf(constrain(h, 0.0f, 100.0f) * 10.0f);
  ponerHex16(payloadPendiente, p10);
  ponerHex16(payloadPendiente + 4, (uint16_t)t10);
  ponerHex16(payloadPendiente + 8, h10);
  ponerHex8(payloadPendiente + 12, minutosValidos);
  if (paquetePendiente) registrarEvento(idPendiente, nPendiente, pmPendiente, "REEMPLAZADO", "Pendiente no enviado");
  idPendiente = rtc.now().unixtime();
  nPendiente = muestrasValidas;
  pmPendiente = p10 / 10.0f;
  ponerHex16(payloadPendiente + 14, (uint16_t)(idPendiente >> 16));
  ponerHex16(payloadPendiente + 18, (uint16_t)idPendiente);
  payloadPendiente[22] = '\0';
  registrarEvento(idPendiente, nPendiente, pmPendiente, "PREPARADO", "Ventana completa desde el encendido");
  paquetePendiente = true;
}

void gestionarVentanaTransmision(unsigned long ahora) {
  if (!ACTIVAR_ENVIO_LORAWAN) return;
  if ((unsigned long)(ahora - marcaVentanaEnvioMs) < PERIODO_ENVIO_MS) return;

  uint32_t idCierre = rtc.now().unixtime();
  if (muestrasVentanaTX > 0) {
    uint8_t minutosValidos = minutosValidosVentanaTX;
    if (minutosValidos > INTERVALO_ENVIO_MINUTOS) minutosValidos = INTERVALO_ENVIO_MINUTOS;
    float promPm = sumaPmVentanaTX / muestrasVentanaTX;
    float promT = sumaTVentanaTX / muestrasVentanaTX;
    float promH = sumaHVentanaTX / muestrasVentanaTX;

    crearPayload(promPm, promT, promH, minutosValidos, muestrasVentanaTX);
    Serial.println(F("===== PROMEDIO DEL INTERVALO ====="));
    Serial.print(F("PM2.5 promedio: ")); Serial.println(promPm, 2);
    Serial.print(F("Temperatura promedio: ")); Serial.println(promT, 2);
    Serial.print(F("Humedad promedio: ")); Serial.println(promH, 2);
    Serial.print(F("Muestras validas: ")); Serial.println(muestrasVentanaTX);
    Serial.print(F("Minutos validos: ")); Serial.println(minutosValidos);
    Serial.println(F("Paquete del intervalo preparado para TTN."));
  } else {
    registrarEvento(idCierre, 0, NAN, "NO_ENVIADO", "Ventana sin muestras validas");
    Serial.println(F("Ventana sin muestras validas; no se transmite."));
  }

  sumaPmVentanaTX = 0.0f;
  sumaTVentanaTX = 0.0f;
  sumaHVentanaTX = 0.0f;
  muestrasVentanaTX = 0;
  minutosValidosVentanaTX = 0;
  marcaVentanaEnvioMs += PERIODO_ENVIO_MS;
  if ((unsigned long)(ahora - marcaVentanaEnvioMs) >= PERIODO_ENVIO_MS) {
    marcaVentanaEnvioMs = ahora;
  }
}

// ------------------ CIERRE DE MINUTO ------------------
void cerrarMinuto() {
  if (!minutoInicializado) return;

  DateTime minutoCerrado(minutoActual * 60UL);
  char fecha[11], hora[9];
  formatearFechaHora(minutoCerrado, fecha, hora);
  hora[6] = '0'; hora[7] = '0'; // etiqueta HH:MM:00

  float promPm = NAN, promT = NAN, promH = NAN;
  if (nValidas > 0) {
    promPm = sumaPm / nValidas;
    promT = sumaT / nValidas;
    promH = sumaH / nValidas;
  }

  // Se conserva el registro de promedios de cada minuto en la microSD.
  if (sdOK) {
    File f = SD.open(ARCH_MIN, FILE_WRITE);
    if (f) {
      f.print(fecha); f.print(','); f.print(hora); f.print(',');
      if (nValidas > 0) {
        f.print(promPm, 2); f.print(',');
        f.print(promT, 2); f.print(',');
        f.print(promH, 2); f.print(',');
      } else {
        f.print(F("NA,NA,NA,"));
      }
      f.println(nValidas);
      f.close();
    } else {
      sdOK = false;
      Serial.println(F("ERROR: escritura PM25MIN.CSV"));
    }
  }

  Serial.print(F("MINUTO "));
  Serial.print(hora);
  Serial.print(F(" | muestras validas: "));
  Serial.println(nValidas);

  // Contar minutos con al menos una muestra valida dentro de la ventana TX.
  if (nValidas > 0 && minutosValidosVentanaTX < 255) minutosValidosVentanaTX++;

  sumaPm = 0; sumaT = 0; sumaH = 0; nValidas = 0;
}

// ------------------ LECTURA 1 s ------------------
void leerYRegistrar() {
  DateTime d;
  if (rtcOK) {
    d = rtc.now();
    uint32_t m = d.unixtime() / 60UL;
    if (!minutoInicializado) {
      minutoActual = m;
      minutoInicializado = true;
    } else if (m != minutoActual) {
      cerrarMinuto();
      minutoActual = m;
    }
  }

  datosValidos = false;
  if (sensorOK) {
    // La API del SEN66 exige todas las salidas, aunque solo usemos tres.
    float auxPm1, auxPm4, auxPm10, auxVoc, auxNox;
    uint16_t auxCo2;
    int16_t err = sen66.readMeasuredValues(
      auxPm1, pm25, auxPm4, auxPm10,
      humedad, temperatura, auxVoc, auxNox, auxCo2
    );
    if (err == 0 && isfinite(pm25) && isfinite(temperatura) &&
        isfinite(humedad) && pm25 >= 0 && pm25 < 6500 &&
        temperatura >= -40 && temperatura <= 125 &&
        humedad >= 0 && humedad <= 100) {
      datosValidos = true;
      sumaPmVentanaTX += pm25;
      sumaTVentanaTX += temperatura;
      sumaHVentanaTX += humedad;
      if (muestrasVentanaTX < 65535) muestrasVentanaTX++;
      if (rtcOK && nValidas < 60) {
        sumaPm += pm25;
        sumaT += temperatura;
        sumaH += humedad;
        nValidas++;
      }
      Serial.print(F("PM2.5=")); Serial.print(pm25, 1);
      Serial.print(F(" T=")); Serial.print(temperatura, 2);
      Serial.print(F(" HR=")); Serial.println(humedad, 2);
    } else {
      Serial.println(F("SEN66: lectura invalida"));
    }
  }
  // No escribir con fechas falsas si falla el RTC.
  if (rtcOK) guardarSegundo(d);
}

// ------------------ COMUNICACION LA66 ------------------
void enviarAT(const char *comando) {
  registrarUART("TX", comando);
  LA66.print(comando);
  LA66.print("\r\n");
  Serial.print(F("AT -> "));
  Serial.println(comando);
}

// Escribir solo al finalizar el seguimiento de cada paquete.
// NA significa que no se pudo determinar el evento.
int8_t ackActivo = -1;
void imprimirEstado(File &f, int8_t valor) {
  if (valor < 0) f.print(F("NA")); else f.print(valor);
}
void registrarEvento(uint32_t id, uint16_t n, float pm, const char *evento, const char *detalle) {
  bool noEnviado = strcmp(evento, "NO_ENVIADO") == 0 || strcmp(evento, "REEMPLAZADO") == 0;
  bool rechazado = strcmp(evento, "RECHAZADO") == 0;
  bool finalTX = strcmp(evento, "TX_VERIFICADA") == 0 || strcmp(evento, "TX_NO_VERIFICADA") == 0;
  if (!noEnviado && !rechazado && !finalTX) return;
  if (!sdOK || !rtcOK) return;
  char fecha[11], hora[9];
  // Etiqueta temporal: cierre de la ventana, no instante de recepcion.
  formatearFechaHora(DateTime(id), fecha, hora);
  File f = SD.open(ARCH_PDR, FILE_WRITE);
  if (!f) { sdOK = false; Serial.println(F("ERROR LORA_TX.CSV")); return; }
  f.print(fecha); f.print(','); f.print(hora); f.print(',');
  f.print(id); f.print(','); f.print(n); f.print(',');
  if (isfinite(pm)) f.print(pm, 1); else f.print(F("NA"));
  f.print(','); imprimirEstado(f, noEnviado ? -1 : (aceptado ? 1 : (rechazado ? 0 : -1)));
  f.print(','); imprimirEstado(f, noEnviado ? 0 : (txDoneVisto ? 1 : (rechazado ? 0 : -1)));
  f.print(','); imprimirEstado(f, (noEnviado || rechazado) ? -1 : ackActivo);
  f.print(','); f.print(evento); f.print(','); f.print('"');
  for (const char *q = detalle; *q; ++q) { if (*q == '"') f.print('"'); f.print(*q); }
  f.println('"'); f.close();
}
void guardarResultadoPDR(bool ack, const char *estado) {
  ackActivo = strcmp(estado, "SIN_RESPUESTA_CFS") == 0 ? -1 : (ack ? 1 : 0);
  if (ack) totalACK++;
  registrarEvento(idActivo, nActivo, pmActivo, txDoneVisto ? "TX_VERIFICADA" : "TX_NO_VERIFICADA", estado);
}

void procesarLineaLA66(char *linea) {
  if (linea[0] == '\0') return;
  Serial.print(F("LA66 -> "));
  Serial.println(linea);
  registrarUART("RX", linea);

  if (estadoRadio != RADIO_IDLE) {
    registrarEvento(idActivo, nActivo, pmActivo, "UART", linea);
    // Solo asociar txDone a un uplink activo, nunca a un JOIN en reposo.
    if (strcmp(linea, "txDone") == 0) {
      txDoneVisto = true;
      registrarEvento(idActivo, nActivo, pmActivo, "TX_DONE", linea);
    }
  }
  // La respuesta numerica de AT+CFS=? solo se interpreta cuando
  // estamos esperando especificamente esa consulta. Asi no se confunde
  // un ACK con el estado de union OTAA.
  if (estadoRadio == ESPERANDO_RESPUESTA_CFS) {
    if (strcmp(linea, "1") == 0 || strcmp(linea, "0") == 0) {
      bool ack = (linea[0] == '1');
      guardarResultadoPDR(ack, ack ? "ACK" : "SIN_ACK");
      estadoRadio = RADIO_IDLE;
      radioOcupadaHasta = millis() + 1000UL;
      return;
    }
  }

  // Respuesta del comando de envio confirmado.
  if (estadoRadio == ESPERANDO_RESPUESTA_ENVIO) {
    if (strcmp(linea, "OK") == 0) {
      // El LA66 acepto el uplink. AT+CFS=? se consulta despues de
      // dejar tiempo para completar TX y las ventanas RX de LoRaWAN.
      totalTransmitidos++;
      aceptado = true;
      registrarEvento(idActivo, nActivo, pmActivo, "ACEPTADO", linea);
      estadoRadio = ESPERANDO_CONSULTA_CFS;
      plazoRadio = millis() + 15000UL;
      radioOcupadaHasta = plazoRadio;
      Serial.println(F("LA66 acepto el uplink confirmado; esperando resultado ACK."));
      return;
    }
    if (strstr(linea, "AT_BUSY_ERROR") != NULL ||
        strstr(linea, "AT_NO_NETWORK_JOINED") != NULL ||
        strstr(linea, "AT_PARAM_ERROR") != NULL) {
      registrarEvento(idActivo, nActivo, pmActivo, "RECHAZADO", linea);
      Serial.println(F("El LA66 no acepto el envio; no se suma a N_Transmitidos."));
      estadoRadio = RADIO_IDLE;
      if (strstr(linea, "AT_NO_NETWORK_JOINED") != NULL) {
        necesitaJoin = true;
        unido = false;
        proximoJoin = millis() + 5000UL;
      }
      radioOcupadaHasta = millis() + 3000UL;
      return;
    }
  }

  // Si el modulo informa que no tiene sesion, se solicita OTAA de nuevo.
  if (strstr(linea, "AT_NO_NETWORK_JOINED") != NULL) {
    Serial.println(F("LA66 sin sesion: programando AT+JOIN"));
    necesitaJoin = true;
    unido = false;
    proximoJoin = millis() + 5000UL;
  }
  if (strstr(linea, "AT_BUSY_ERROR") != NULL) {
    Serial.println(F("LA66 ocupado: conservar registros en microSD"));
  }
  if (strstr(linea, "AT+NJS=1") != NULL) {
    unido = true;
    necesitaJoin = false;
  }
  if (strstr(linea, "AT+NJS=0") != NULL) {
    unido = false;
  }
}

void recibirLA66() {
  while (LA66.available() > 0) {
    char c = (char)LA66.read();
    if (c == '\r') continue;
    if (c == '\n') {
      lineaLA66[posLineaLA66] = '\0';
      procesarLineaLA66(lineaLA66);
      posLineaLA66 = 0;
    } else if (posLineaLA66 < sizeof(lineaLA66) - 1) {
      lineaLA66[posLineaLA66++] = c;
    } else {
      posLineaLA66 = 0;
    }
  }
}

void gestionarLA66() {
  if (!ACTIVAR_ENVIO_LORAWAN) return;
  unsigned long ahora = millis();

  // Esperar 15 s despues de que el LA66 acepte el uplink y luego
  // consultar el estado de confirmacion del ultimo envio.
  if (estadoRadio == ESPERANDO_CONSULTA_CFS &&
      (long)(ahora - plazoRadio) >= 0) {
    enviarAT("AT+CFS=?");
    estadoRadio = ESPERANDO_RESPUESTA_CFS;
    plazoRadio = ahora + 4000UL;
    radioOcupadaHasta = plazoRadio;
    return;
  }

  // Si la consulta no devuelve 0/1 dentro del plazo, se registra como
  // confirmacion no recibida/no verificable; no se inventa un ACK.
  if (estadoRadio == ESPERANDO_RESPUESTA_CFS &&
      (long)(ahora - plazoRadio) >= 0) {
    guardarResultadoPDR(false, "SIN_RESPUESTA_CFS");
    estadoRadio = RADIO_IDLE;
    radioOcupadaHasta = ahora + 1000UL;
    return;
  }

  // Si el comando de envio no responde, no se contabiliza como transmitido
  // porque no tenemos confirmacion de que el LA66 lo haya aceptado.
  if (estadoRadio == ESPERANDO_RESPUESTA_ENVIO &&
      (long)(ahora - plazoRadio) >= 0) {
    registrarEvento(idActivo, nActivo, pmActivo, txDoneVisto ? "TX_VERIFICADA" : "TX_NO_VERIFICADA", "Timeout de respuesta AT");
    Serial.println(F("TIEMPO AGOTADO esperando respuesta de AT+SENDB; envio no contabilizado."));
    estadoRadio = RADIO_IDLE;
    radioOcupadaHasta = ahora + 1000UL;
    return;
  }

  if (estadoRadio != RADIO_IDLE) return;

  // Unir solo si LA66 aviso explicitamente que no tiene sesion.
  if (!cierreIniciado && necesitaJoin && (long)(ahora - proximoJoin) >= 0 &&
      (long)(ahora - radioOcupadaHasta) >= 0) {
    enviarAT("AT+JOIN");
    necesitaJoin = false;
    radioOcupadaHasta = ahora + 30000UL;
    Serial.println(F("OTAA solicitado; ver eventos de union en TTN"));
    return;
  }

  // Enviar un paquete confirmado: confirm_status=01, FPort=2, longitud=11.
  if (paquetePendiente &&
      (long)(ahora - radioOcupadaHasta) >= 0) {
    DateTime d = rtcOK ? rtc.now() : DateTime(F(__DATE__), F(__TIME__));
    char fecha[11], hora[9];
    formatearFechaHora(d, fecha, hora);
    strncpy(fechaEnvioPDR, fecha, sizeof(fechaEnvioPDR));
    strncpy(horaEnvioPDR, hora, sizeof(horaEnvioPDR));

    idActivo = idPendiente; nActivo = nPendiente; pmActivo = pmPendiente;
    txDoneVisto = false; aceptado = false; ackActivo = -1;
    registrarEvento(idActivo, nActivo, pmActivo, "SOLICITUD", "AT+SENDB");
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "AT+SENDB=01,2,11,%s", payloadPendiente);
    enviarAT(cmd);
    estadoRadio = ESPERANDO_RESPUESTA_ENVIO;
    plazoRadio = ahora + 5000UL;
    radioOcupadaHasta = ahora + 6000UL;
    paquetePendiente = false;
    Serial.println(F("Uplink CONFIRMADO solicitado; esperando OK y luego ACK."));
    return;
  }
}

// ------------------ LCD ORIGINAL EN 3 VISTAS ------------------
void mostrarLCD() {
  if (pantalla == 0) {
    limpiarFila(0); lcd.print(F("PROYECTO SEN66 UNSA"));
    limpiarFila(1);
    if (datosValidos) { lcd.print(F("PM2.5:")); lcd.print(pm25, 1); lcd.print(F(" ug/m3")); }
    else lcd.print(F("PM2.5: SIN DATOS"));
    limpiarFila(2);
    if (datosValidos) { lcd.print(F("TEMP:")); lcd.print(temperatura, 1); lcd.print(F(" C")); }
    else lcd.print(F("TEMP: SIN DATOS"));
    limpiarFila(3);
    if (datosValidos) { lcd.print(F("HUM:")); lcd.print(humedad, 1); lcd.print(F(" %")); }
    else lcd.print(F("HUM: SIN DATOS"));
  } else if (pantalla == 1) {
    limpiarFila(0); lcd.print(F("UNIVERSIDAD UNSA"));
    limpiarFila(1); lcd.print(F("PROYECTO SEN66"));
    limpiarFila(2); lcd.print(F("AGUILAR Y QUISPE"));
    limpiarFila(3); lcd.print(F("MONITOREO PM2.5"));
  } else {
    limpiarFila(0); lcd.print(F("RELOJ DS3231"));
    limpiarFila(1);
    if (rtcOK) {
      DateTime d = rtc.now();
      char fecha[11], hora[9];
      formatearFechaHora(d, fecha, hora);
      lcd.print(F("Fecha:")); lcd.print(fecha);
      limpiarFila(2); lcd.print(F("Hora: ")); lcd.print(hora);
    } else {
      lcd.print(F("ERROR RTC"));
      limpiarFila(2);
    }
    limpiarFila(3);
    lcd.print(F("SD:")); lcd.print(sdOK ? F("OK ") : F("ERR"));
    lcd.print(F(" LA66:")); lcd.print(F("UART"));
  }
}

// ------------------ SETUP ------------------
void setup() {
  Serial.begin(115200);
  LA66.begin(9600);
  LA66.listen();
  Wire.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print(F(" UNIVERSIDAD UNSA"));
  lcd.setCursor(0, 1); lcd.print(F(" PROYECTO SEN66"));
  lcd.setCursor(0, 2); lcd.print(F(" AGUILAR Y QUISPE"));
  lcd.setCursor(0, 3); lcd.print(F(" INICIANDO..."));
  Serial.println(F("SISTEMA SEN66 - UNSA - LA66"));
  delay(2000);

  iniciarRTC();
  iniciarSD();
  iniciarSensor();
  lcd.clear();

  unsigned long ahora = millis();
  marcaLectura = ahora;
  marcaLCD = ahora - PERIODO_LCD;
  marcaCambio = ahora;

  if (rtcOK) {
    // El cronometro arranca al terminar la inicializacion, sin esperar
    // a una frontera de minuto del DS3231.
    inicioRTC = rtc.now().unixtime();
    finRTC = inicioRTC + DURACION_PRUEBA_MINUTOS * 60UL;
    inicioMonitoreoMs = millis();
    marcaVentanaEnvioMs = inicioMonitoreoMs;
    minutoActual = inicioRTC / 60UL;
    minutoInicializado = true;
    esperandoInicio = false;
    if (sdOK) {
      registrarRUN("PLAN", "Inicio inmediato al encender; duracion 15 horas; envio cada 10 minutos");
      registrarRUN("INICIO", "Inicio inmediato de adquisicion SEN66 y cronometro de 15 horas");
    }
    Serial.println(F("MONITOREO INICIADO: 15 horas desde el encendido."));
    Serial.println(F("Lectura SEN66 cada 1 segundo; uplink cada 10 minutos desde el inicio."));
  } else {
    Serial.println(F("ERROR: no se inicia el cronometro porque el RTC no esta disponible."));
  }
  Serial.println(F("Registro UART: CFS y txDone; PDR se calcula con TTN."));
  Serial.println(F("OK no equivale a TX; ACK no equivale a recepcion de aplicacion."));
}

// ------------------ LOOP ------------------
void loop() {
  if (monitoreoFinalizado) return;
  unsigned long ahora = millis();

  // El RTC es necesario para fechar los cinco CSV. Si no fue detectado,
  // no se ejecuta una prueba sin trazabilidad temporal.
  if (esperandoInicio) {
    recibirLA66();
    return;
  }

  recibirLA66();

  if (!cierreIniciado) {
    if (ahora - marcaLectura >= PERIODO_LECTURA) {
      marcaLectura += PERIODO_LECTURA;
      // Evitar lecturas consecutivas si hubo un bloqueo largo.
      if (ahora - marcaLectura >= PERIODO_LECTURA) marcaLectura = ahora;
      leerYRegistrar();
    }

    // Ventanas exactas de 10 minutos contadas desde el encendido.
    gestionarVentanaTransmision(ahora);

    // La duracion se controla con millis(), no con la hora civil del RTC.
    if ((unsigned long)(ahora - inicioMonitoreoMs) >= DURACION_PRUEBA_MINUTOS * 60000UL) {
      cierreIniciado = true;
      inicioCierre = ahora;
      if (minutoInicializado && rtcOK) {
        guardandoCierreParcial = (rtc.now().unixtime() / 60UL == minutoActual);
        if (nValidas > 0 || !guardandoCierreParcial) cerrarMinuto();
      }
      Serial.println(F("Duracion de 15 horas cumplida; cerrando archivos y ultima transmision."));
    }
  }

  if (cierreIniciado) {
    recibirLA66();
    gestionarLA66();
    if ((estadoRadio == RADIO_IDLE && !paquetePendiente) || ahora - inicioCierre >= 90000UL) {
      if (estadoRadio != RADIO_IDLE) registrarEvento(idActivo, nActivo, pmActivo, txDoneVisto ? "TX_VERIFICADA" : "TX_NO_VERIFICADA", "Fin de seguimiento");
      if (paquetePendiente) registrarEvento(idPendiente, nPendiente, pmPendiente, "NO_ENVIADO", "Fin de monitoreo");
      if (sdOK) registrarRUN("FIN", "Monitoreo finalizado despues de 15 horas; revisar LORA_TX y TTN para recepcion efectiva");
      monitoreoFinalizado = true;
      lcd.clear(); lcd.setCursor(0,0); lcd.print(F("MONITOREO TERMINADO"));
      Serial.println(F("MONITOREO FINALIZADO"));
    }
    return;
  }

  if (ahora - marcaCambio >= CAMBIO_PANTALLA) {
    marcaCambio = ahora;
    pantalla = (pantalla + 1) % 3;
    lcd.clear();
  }
  if (ahora - marcaLCD >= PERIODO_LCD) {
    marcaLCD = ahora;
    mostrarLCD();
  }

  recibirLA66();
  gestionarLA66();
}
