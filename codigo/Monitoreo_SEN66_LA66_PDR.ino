/*
  Proyecto SEN66 - UNSA
  Arduino Mega 2560 + SEN66 + LCD 20x4 + DS3231 + microSD + Dragino LA66

  - Lee PM2.5, temperatura y humedad cada ~1 s.
  - Guarda cada lectura (valida o no) en PM25SEG.CSV.
  - Calcula los promedios de cada minuto del DS3231 y los guarda
    en PM25MIN.CSV, incluyendo el numero de muestras validas.
  - Calcula el promedio real de 10 minutos y envia 1 paquete LoRaWAN (7 bytes).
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
const char ARCH_PDR[] = "PDR.CSV";
const bool ACTIVAR_ENVIO_LORAWAN = true;

// ------------------ TIEMPOS ------------------
const unsigned long PERIODO_LECTURA = 1000UL;
const unsigned long PERIODO_LCD = 1000UL;
const unsigned long CAMBIO_PANTALLA = 4000UL;

// Duracion maxima del monitoreo: cambiar 8 por 9, 14, etc.
const unsigned long DURACION_HORAS = 8UL;
const unsigned long DURACION_MONITOREO_MS = DURACION_HORAS * 60UL * 60UL * 1000UL;
unsigned long inicioMonitoreoMs = 0;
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

// Acumuladores de la ventana de 10 minutos.
// Se activan al llegar al primer limite exacto de 10 minutos del RTC.
bool ventana10Activa = false;
float sumaPm10 = 0.0f;
float sumaT10 = 0.0f;
float sumaH10 = 0.0f;
uint16_t muestras10 = 0;
uint8_t minutosValidos10 = 0;

// ------------------ ESTADO LA66 ------------------
bool unido = false;
bool necesitaJoin = false;
unsigned long proximoJoin = 0;
unsigned long radioOcupadaHasta = 0;

char lineaLA66[120];
uint8_t posLineaLA66 = 0;
bool paquetePendiente = false;
char payloadPendiente[15];  // 7 bytes; ultimo byte = minutos validos (0 a 10)

// Estado de un uplink confirmado y consulta posterior del ACK.
enum EstadoRadio { RADIO_IDLE, ESPERANDO_RESPUESTA_ENVIO, ESPERANDO_CONSULTA_CFS, ESPERANDO_RESPUESTA_CFS };
EstadoRadio estadoRadio = RADIO_IDLE;
unsigned long plazoRadio = 0;
uint32_t totalTransmitidos = 0; // desde el ultimo encendido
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
  if (!abrirOCrearCSV(ARCH_SEG,
      "Fecha,Hora,PM2.5_ug_m3,Temperatura_C,Humedad_pct,Valida") ||
      !abrirOCrearCSV(ARCH_MIN,
      "Fecha,Minuto,PM2.5_prom_ug_m3,Temperatura_prom_C,Humedad_prom_pct,N_validas") ||
      !abrirOCrearCSV(ARCH_PDR,
      "Fecha,Hora,N_Transmitidos_periodo,N_ACK_periodo,PDR_ventana_pct,Transmitidos_acumulados_desde_encendido,ACK_acumulados_desde_encendido,PDR_acumulado_pct,Estado")) {
    sdOK = false;
    Serial.println(F("ERROR: no se pudieron crear CSV"));
    return;
  }
  Serial.println(F("microSD OK: PM25SEG.CSV, PM25MIN.CSV y PDR.CSV"));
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

void crearPayload(float p, float t, float h, uint8_t n) {
  // 2 bytes PM2.5 (x10, sin signo)
  // 2 bytes T (x10, int16 con signo, complemento a dos)
  // 2 bytes humedad (x10, sin signo)
  // 1 byte de cantidad de minutos validos dentro de la ventana (0 a 10)
  uint16_t p10 = (uint16_t)roundf(constrain(p, 0.0f, 6500.0f) * 10.0f);
  int16_t t10 = (int16_t)roundf(constrain(t, -40.0f, 125.0f) * 10.0f);
  uint16_t h10 = (uint16_t)roundf(constrain(h, 0.0f, 100.0f) * 10.0f);
  ponerHex16(payloadPendiente, p10);
  ponerHex16(payloadPendiente + 4, (uint16_t)t10);
  ponerHex16(payloadPendiente + 8, h10);
  ponerHex8(payloadPendiente + 12, n);
  payloadPendiente[14] = '\0';
  if (paquetePendiente) {
    Serial.println(F("AVISO: se reemplazo un promedio no transmitido; queda en SD"));
  }
  paquetePendiente = true;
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

  // Acumular las sumas y muestras de cada minuto para obtener
  // un promedio ponderado real de todas las lecturas de 10 minutos.
  if (ventana10Activa && nValidas > 0) {
    sumaPm10 += sumaPm;
    sumaT10 += sumaT;
    sumaH10 += sumaH;
    muestras10 += nValidas;
    minutosValidos10++;
  }

  // minutoActual es el minuto que acaba de cerrarse.
  // Al cerrar un minuto terminado en 9, se completa la ventana de 10 min.
  if (((minutoActual + 1UL) % 10UL) == 0UL) {
    if (ventana10Activa && muestras10 > 0 && ACTIVAR_ENVIO_LORAWAN) {
      float promPm10 = sumaPm10 / muestras10;
      float promT10 = sumaT10 / muestras10;
      float promH10 = sumaH10 / muestras10;

      crearPayload(promPm10, promT10, promH10, minutosValidos10);

      Serial.println(F("===== PROMEDIO DE 10 MINUTOS ====="));
      Serial.print(F("PM2.5 promedio: ")); Serial.println(promPm10, 2);
      Serial.print(F("Temperatura promedio: ")); Serial.println(promT10, 2);
      Serial.print(F("Humedad promedio: ")); Serial.println(promH10, 2);
      Serial.print(F("Minutos validos: ")); Serial.println(minutosValidos10);
      Serial.println(F("Paquete de 10 minutos preparado para TTN."));
    } else if (ventana10Activa) {
      Serial.println(F("Ventana de 10 minutos sin muestras validas; no se transmite."));
    }

    // Reiniciar acumuladores y comenzar una nueva ventana exacta de 10 min.
    sumaPm10 = 0.0f;
    sumaT10 = 0.0f;
    sumaH10 = 0.0f;
    muestras10 = 0;
    minutosValidos10 = 0;
    ventana10Activa = true;
  }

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
      if (rtcOK) {
        sumaPm += pm25;
        sumaT += temperatura;
        sumaH += humedad;
        if (nValidas < 60) nValidas++;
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
  LA66.print(comando);
  LA66.print("\r\n");
  Serial.print(F("AT -> "));
  Serial.println(comando);
}

void guardarResultadoPDR(bool ack, const char *estado) {
  if (ack) totalACK++;
  float pdrVentana = ack ? 100.0f : 0.0f;
  float pdrAcumulado = (totalTransmitidos > 0)
    ? (100.0f * (float)totalACK / (float)totalTransmitidos) : 0.0f;

  Serial.println(F("===== RESULTADO PDR ====="));
  Serial.print(F("Transmitidos confirmados: ")); Serial.println(totalTransmitidos);
  Serial.print(F("ACK recibidos: ")); Serial.println(totalACK);
  Serial.print(F("PDR de este paquete: ")); Serial.print(pdrVentana, 2); Serial.println(F(" %"));
  Serial.print(F("PDR acumulado desde encendido: ")); Serial.print(pdrAcumulado, 2); Serial.println(F(" %"));

  if (sdOK) {
    File f = SD.open(ARCH_PDR, FILE_WRITE);
    if (f) {
      f.print(fechaEnvioPDR); f.print(',');
      f.print(horaEnvioPDR); f.print(',');
      f.print(1); f.print(','); // un uplink aceptado en esta ventana
      f.print(ack ? 1 : 0); f.print(',');
      f.print(pdrVentana, 2); f.print(',');
      f.print(totalTransmitidos); f.print(',');
      f.print(totalACK); f.print(',');
      f.print(pdrAcumulado, 2); f.print(',');
      f.println(estado);
      f.close();
    } else {
      sdOK = false;
      Serial.println(F("ERROR: escritura PDR.CSV"));
    }
  }
}

void procesarLineaLA66(char *linea) {
  if (linea[0] == '\0') return;
  Serial.print(F("LA66 -> "));
  Serial.println(linea);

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
      estadoRadio = ESPERANDO_CONSULTA_CFS;
      plazoRadio = millis() + 15000UL;
      radioOcupadaHasta = plazoRadio;
      Serial.println(F("LA66 acepto el uplink confirmado; esperando resultado ACK."));
      return;
    }
    if (strstr(linea, "AT_BUSY_ERROR") != NULL ||
        strstr(linea, "AT_NO_NETWORK_JOINED") != NULL ||
        strstr(linea, "AT_PARAM_ERROR") != NULL) {
      Serial.println(F("El LA66 no acepto el envio; no se suma a N_Transmitidos."));
      estadoRadio = RADIO_IDLE;
      paquetePendiente = false;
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
    Serial.println(F("TIEMPO AGOTADO esperando respuesta de AT+SENDB; envio no contabilizado."));
    estadoRadio = RADIO_IDLE;
    paquetePendiente = false;
    radioOcupadaHasta = ahora + 1000UL;
    return;
  }

  if (estadoRadio != RADIO_IDLE) return;

  // Unir solo si LA66 aviso explicitamente que no tiene sesion.
  if (necesitaJoin && (long)(ahora - proximoJoin) >= 0 &&
      (long)(ahora - radioOcupadaHasta) >= 0) {
    enviarAT("AT+JOIN");
    necesitaJoin = false;
    radioOcupadaHasta = ahora + 30000UL;
    Serial.println(F("OTAA solicitado; ver eventos de union en TTN"));
    return;
  }

  // Enviar un paquete confirmado: confirm_status=01, FPort=2, longitud=7.
  if (paquetePendiente &&
      (long)(ahora - radioOcupadaHasta) >= 0) {
    DateTime d = rtcOK ? rtc.now() : DateTime(F(__DATE__), F(__TIME__));
    char fecha[11], hora[9];
    formatearFechaHora(d, fecha, hora);
    strncpy(fechaEnvioPDR, fecha, sizeof(fechaEnvioPDR));
    strncpy(horaEnvioPDR, hora, sizeof(horaEnvioPDR));

    char cmd[48];
    snprintf(cmd, sizeof(cmd), "AT+SENDB=01,2,7,%s", payloadPendiente);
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
  inicioMonitoreoMs = ahora;
  marcaLectura = ahora;
  marcaLCD = ahora - PERIODO_LCD;
  marcaCambio = ahora;
  Serial.println(F("LA66: promedio real de 10 minutos; uplink CONFIRMADO al cierre de cada ventana."));
  Serial.println(F("PDR: se consulta AT+CFS=? despues de cada uplink confirmado."));
  Serial.println(F("N_Transmitidos cuenta comandos AT+SENDB aceptados con OK; N_ACK cuenta estados CFS=1."));
}

// ------------------ LOOP ------------------
void loop() {
  if (monitoreoFinalizado) return;
  unsigned long ahora = millis();
  if ((unsigned long)(ahora - inicioMonitoreoMs) >= DURACION_MONITOREO_MS) {
    monitoreoFinalizado = true;
    // Conservar los datos validos del ultimo minuto, aunque sea parcial.
    if (minutoInicializado && nValidas > 0) cerrarMinuto();
    Serial.println(F("MONITOREO FINALIZADO: duracion programada cumplida."));
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("MONITOREO TERMINADO"));
    return;
  }
  recibirLA66();

  if (ahora - marcaLectura >= PERIODO_LECTURA) {
    marcaLectura += PERIODO_LECTURA;
    // Evitar leer multiples veces seguidas si hubo un bloqueo largo.
    if (ahora - marcaLectura >= PERIODO_LECTURA) marcaLectura = ahora;
    leerYRegistrar();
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