/* SEN66 - UNSA | Reconstruccion funcional 9H (posterior a 2026-11-18)
 * Perfil para nuevas pruebas: 9 h, 07:30-16:30 local, ventanas de 10 min.
 * Payload de 11 bytes, FPort 2. No es el firmware historico recuperado.
 * Los promedios se calculan desde las muestras validas registradas a 2 decimales.
 * RTC en hora local (Peru UTC-5); ID = cierre de ventana en escala RTC.
 * No cambia configuracion regional, claves, reloj ni conexiones fisicas.
 * Requiere archivos nuevos en SD y reloj verificado antes de la prueba.
 * V3 candidata: validar en banco con las bibliotecas y firmware LA66 reales.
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

LiquidCrystal_I2C lcd(0x27,20,4);
SensirionI2cSen66 sen66;
RTC_DS3231 rtc;
SoftwareSerial LA66(10,11);
const uint8_t PIN_CS_SD=49;
const uint32_t DURACION_MIN=9UL*60UL;
const bool INICIO_FIJO=true; // false: siguiente frontera de 10 min.
const uint8_t HORA_INICIO=7, MINUTO_INICIO=30;
// INICIO_FIJO requiere arrancar antes de la hora prevista en la fecha real del RTC.
const uint8_t VENTANA_MIN=10;
const uint32_t VENTANA_S=VENTANA_MIN*60UL;
const bool ACTIVAR_LORA=true;
// TTN Sandbox: verificar presupuesto de airtime y downlinks antes de la prueba.
// Confirmados solo en una red/prueba autorizada y con CFS validado en el LA66 real.
const bool UPLINK_CONFIRMADO=false;
const char SEG[]="PM25SEG.CSV", MIN[]="PM25MIN.CSV", TX[]="LORA_TX.CSV";
const char UARTLOG[]="UART.CSV", RUN[]="RUN.CSV";
uint32_t inicio=0, fin=0, siguiente=0, referenciaRTC=0, referenciaMs=0;
uint32_t ultimaConsulta=0, reloj=0, ultimoLCD=0, cierreMs=0, ultimoCierre=0;
bool terminado=false, iniciado=false, cerrando=false, sdOK=false, rtcOK=false;
float pm=NAN, temp=NAN, hr=NAN;
bool valida=false;
// Centésimas enteras: las sumas reproducen los valores almacenados.
// Maximo PM: 6000*100*600 = 360000000, dentro de int32_t.
int32_t p100=0,t100=0,h100=0;
int32_t sumP=0,sumT=0,sumH=0, winP=0,winT=0,winH=0;
uint8_t nMin=0,nMinWin=0;
uint16_t nWin=0;
struct Paquete {uint32_t id; uint16_t muestras; uint8_t minutos; int32_t p100,t100,h100; char hex[23];};
Paquete pendiente={}, activo={};
bool hayPendiente=false, hayActivo=false;
int8_t aceptado=-1, txDone=-1, ack=-1, respuestaCFS=-1;
bool uartAmbigua=false, radioIncierta=false;
enum Radio {IDLE, RESP_ENVIO, ESPERA_FINAL, RESP_CFS};
Radio radio=IDLE;
uint32_t plazo=0;
char linea[160]; uint8_t pos=0; bool desborde=false;

void detener(const char *motivo) {
  terminado=true; Serial.print(F("DETENIDO: ")); Serial.println(motivo);
  lcd.clear(); lcd.print(F("PRUEBA DETENIDA")); lcd.setCursor(0,1); lcd.print(motivo);
}
void csvText(File &f,const char *s) {
  f.print('"'); for (;*s;s++){ if(*s=='"') f.print('"'); f.print(*s); } f.print('"');
}
void fechaHora(File &f,uint32_t t){
  DateTime d(t); char b[22];
  snprintf(b,sizeof(b),"%04u-%02u-%02u,%02u:%02u:%02u",(unsigned)d.year(),(unsigned)d.month(),(unsigned)d.day(),(unsigned)d.hour(),(unsigned)d.minute(),(unsigned)d.second());
  f.print(b);
}
// Redondeo entero al mas cercano; empate alejandose de cero.
int32_t dividirRedondeado(int32_t suma,uint16_t n){
  if(!n)return 0;
  return suma>=0?(suma+n/2)/n:-((-suma+n/2)/n);
}
void centesimas(File &f,int32_t v,bool valido){
  if(!valido){f.print(F("NA"));return;}
  if(v<0){f.print('-');v=-v;}
  f.print((long)(v/100));f.print('.');
  if(v%100<10)f.print('0');f.print((long)(v%100));
}
void estado(File &f,int8_t x){if(x<0) f.print(F("NA")); else f.print(x);}
File abrir(const char *nombre){
  if(!sdOK || terminado) return File();
  File f=SD.open(nombre,FILE_WRITE);
  if(!f){sdOK=false; detener("ERROR SD OPEN");} return f;
}
bool cerrar(File &f){
  f.flush(); bool ok=!f.getWriteError(); f.close();
  if(!ok){sdOK=false; detener("ERROR SD WRITE");} return ok;
}
bool crear(const char *nombre,const char *cab){
  File f=SD.open(nombre,FILE_WRITE); if(!f)return false;
  f.println(cab); return cerrar(f);
}
void eventoRun(const char *ev,const char *detalle){
  File f=abrir(RUN); if(!f)return;
  fechaHora(f,reloj); f.print(','); f.print(inicio);f.print(',');f.print(fin);f.print(','); f.print(ev);f.print(',');csvText(f,detalle);f.println(); cerrar(f);
}
void logUART(const char *dir,const char *s){
  File f=abrir(UARTLOG); if(!f)return;
  fechaHora(f,reloj);f.print(',');f.print(millis());f.print(',');f.print(hayActivo?activo.id:0UL);f.print(',');f.print(dir);f.print(',');csvText(f,s);f.println();cerrar(f);
}
void logTX(const Paquete &p,int8_t a,int8_t t,int8_t k,const char *ev,const char *detalle){
  File f=abrir(TX);if(!f)return;
  fechaHora(f,reloj);f.print(',');f.print(p.id);f.print(',');f.print(p.muestras);f.print(',');f.print(p.minutos);f.print(',');f.print(p.hex[0]?p.hex:"NA");f.print(',');estado(f,a);f.print(',');estado(f,t);f.print(',');estado(f,k);f.print(',');f.print(ev);f.print(',');csvText(f,detalle);f.print(',');
  centesimas(f,p.p100,p.muestras>0);f.print(',');centesimas(f,p.t100,p.muestras>0);f.print(',');centesimas(f,p.h100,p.muestras>0);f.println();cerrar(f);
}
void guardarSeg(uint32_t t,const char *motivo){
  File f=abrir(SEG);if(!f)return;fechaHora(f,t);f.print(',');
  centesimas(f,p100,valida);f.print(',');centesimas(f,t100,valida);f.print(',');centesimas(f,h100,valida);f.print(',');f.print(valida?1:0);f.print(',');f.println(motivo);cerrar(f);
}
void leerSensor(){
  valida=false; uint8_t padding=0; bool lista=false;
  int16_t e=sen66.getDataReady(padding,lista);
  if(e){guardarSeg(siguiente,"ERROR_DATA_READY");return;}
  if(!lista){guardarSeg(siguiente,"NO_NUEVA_MUESTRA");return;}
  float p1,p4,p10,voc,nox;uint16_t co2;
  e=sen66.readMeasuredValues(p1,pm,p4,p10,hr,temp,voc,nox,co2);
  valida=!e&&isfinite(pm)&&isfinite(temp)&&isfinite(hr)&&pm>=0&&pm<=6000&&temp>=-40&&temp<=125&&hr>=0&&hr<=100;
  if(valida){
    p100=(int32_t)roundf(pm*100.0f);t100=(int32_t)roundf(temp*100.0f);h100=(int32_t)roundf(hr*100.0f);
    sumP+=p100;sumT+=t100;sumH+=h100;nMin++;
  }
  guardarSeg(siguiente,e?"ERROR_LECTURA":(valida?"OK":"FUERA_RANGO_O_NAN"));
}
void preparar(uint32_t id){
  Paquete p={};p.id=id;p.muestras=nWin;p.minutos=nMinWin;
  if(nWin){
    p.p100=dividirRedondeado(winP,nWin);p.t100=dividirRedondeado(winT,nWin);p.h100=dividirRedondeado(winH,nWin);
    // Payload a una decimal directamente desde la suma; sin doble redondeo.
    uint16_t p10=(uint16_t)dividirRedondeado(winP,nWin*10U);
    int16_t t10=(int16_t)dividirRedondeado(winT,nWin*10U);
    uint16_t h10=(uint16_t)dividirRedondeado(winH,nWin*10U);
    snprintf(p.hex,sizeof(p.hex),"%04X%04X%04X%02X%08lX",(unsigned)p10,(unsigned)(uint16_t)t10,(unsigned)h10,(unsigned)nMinWin,(unsigned long)id);
  }
  logTX(p,-1,-1,-1,"VENTANA","Cierre programado");
  if(terminado)return;
  if(!nWin||!ACTIVAR_LORA||radioIncierta){logTX(p,-1,0,-1,"FINAL_NO_ENVIADO",!nWin?"Sin muestras validas":(!ACTIVAR_LORA?"Radio desactivada":"Radio incierta; requiere revision"));return;}
  if(hayPendiente)logTX(pendiente,-1,0,-1,"FINAL_NO_ENVIADO","Pendiente reemplazado");
  pendiente=p;hayPendiente=true;
}
void cerrarMinuto(uint32_t tFin){
  File f=abrir(MIN);if(!f)return;fechaHora(f,tFin-60UL);f.print(',');
  centesimas(f,dividirRedondeado(sumP,nMin),nMin>0);f.print(',');centesimas(f,dividirRedondeado(sumT,nMin),nMin>0);f.print(',');centesimas(f,dividirRedondeado(sumH,nMin),nMin>0);f.print(',');f.println(nMin);
  if(!cerrar(f))return;
  if(nMin){winP+=sumP;winT+=sumT;winH+=sumH;nWin+=nMin;nMinWin++;}
  sumP=sumT=sumH=0;nMin=0;
  if((tFin-inicio)%VENTANA_S==0){preparar(tFin);winP=winT=winH=0;nWin=0;nMinWin=0;}
}
void finalizarRadio(const char *detalle){
  if(hayActivo){
    // txDone es evidencia local, no cantidad de emisiones RF ni recepcion TTN.
    if(uartAmbigua){txDone=-1;ack=-1;}
    logTX(activo,aceptado,txDone,ack,"FINAL",detalle);
  }
  hayActivo=false;radio=IDLE;
}
void enviarAT(const char *s){logUART("TX",s);if(!terminado){LA66.print(s);LA66.print("\r\n");}}
void procesarLinea(char *s){
  while(*s==' '||*s=='\t')s++;
  size_t n=strlen(s);while(n&&(s[n-1]==' '||s[n-1]=='\t'))s[--n]=0;
  if(!n)return;logUART("RX",s);if(terminado)return;
  if(!hayActivo){if(!strcmp(s,"txDone")||!strcmp(s,"OK")){radioIncierta=true;eventoRun("RADIO_INCIERTA","Respuesta tardia sin solicitud activa");}return;}
  if(!strcmp(s,"txDone")){txDone=1;logTX(activo,aceptado,txDone,ack,"TX_DONE","Evento UART literal");return;}
  if(radio==RESP_ENVIO){
    if(!strcmp(s,"OK")){aceptado=1;logTX(activo,aceptado,txDone,ack,"ACEPTADO","OK");radio=ESPERA_FINAL;plazo=millis()+20000UL;return;}
    if(!strcmp(s,"AT_BUSY_ERROR")||!strcmp(s,"AT_NO_NETWORK_JOINED")||!strcmp(s,"AT_PARAM_ERROR")){
      if(txDone==1){uartAmbigua=true;radioIncierta=true;aceptado=-1;}else{aceptado=0;txDone=0;}
      finalizarRadio(s);return;
    }
  }
  if(radio==RESP_CFS){
    if(!strcmp(s,"0")||!strcmp(s,"1")){respuestaCFS=s[0]-'0';return;}
    if(!strcmp(s,"OK")&&respuestaCFS>=0){ack=respuestaCFS;finalizarRadio("CFS registrado");return;}
  }
}
void recibirRadio(){
  // Registro por linea; SoftwareSerial puede perder bytes bajo carga SD/I2C.
  // Un desborde invalida la atribucion; conservar la incidencia.
  if(LA66.overflow()){uartAmbigua=true;radioIncierta=true;logUART("ERROR","SOFTWARESERIAL_OVERFLOW");}
  while(!terminado&&LA66.available()){
    char c=(char)LA66.read();if(c=='\r')continue;
    if(c=='\n'){
      linea[pos]=0;
      if(desborde){logUART("TRUNCADA",linea);uartAmbigua=true;radioIncierta=true;}else procesarLinea(linea);
      pos=0;desborde=false;
    }else if(pos<sizeof(linea)-1)linea[pos++]=c;else desborde=true;
  }
}
void gestionarRadio(){
  uint32_t m=millis();
  if(hayActivo&&(int32_t)(m-plazo)>=0){
    if(radio==RESP_ENVIO){radioIncierta=true;finalizarRadio("TIMEOUT_ENVIO");}
    else if(radio==ESPERA_FINAL){
      if(UPLINK_CONFIRMADO&&!uartAmbigua&&txDone==1){respuestaCFS=-1;radio=RESP_CFS;plazo=m+5000UL;enviarAT("AT+CFS=?");}
      else finalizarRadio("Fin de ventana de seguimiento UART");
    }else if(radio==RESP_CFS){radioIncierta=true;finalizarRadio("TIMEOUT_CFS");}
  }
  if(terminado||hayActivo||!hayPendiente)return;
  if(radioIncierta){logTX(pendiente,-1,0,-1,"FINAL_NO_ENVIADO","Radio incierta");hayPendiente=false;return;}
  activo=pendiente;hayPendiente=false;hayActivo=true;aceptado=txDone=ack=-1;uartAmbigua=false;
  radio=RESP_ENVIO;plazo=m+5000UL;
  logTX(activo,-1,-1,-1,"SOLICITUD","AT+SENDB");
  char cmd[50];snprintf(cmd,sizeof(cmd),"AT+SENDB=%s,2,11,%s",UPLINK_CONFIRMADO?"01":"00",activo.hex);enviarAT(cmd);
}
void abortar(const char *motivo){eventoRun("ABORTADO",motivo);if(!terminado)detener(motivo);}
void actualizarLCD(){
  if(millis()-ultimoLCD<4000UL)return;ultimoLCD=millis();lcd.clear();
  lcd.print(F("UNSA SEN66"));lcd.setCursor(0,1);
  if(!iniciado){lcd.print(F("ESPERANDO INICIO"));return;}
  lcd.print(F("PM2.5:"));if(valida)lcd.print(pm,1);else lcd.print(F("NA"));
  lcd.setCursor(0,2);lcd.print(F("T:"));if(valida)lcd.print(temp,1);else lcd.print(F("NA"));lcd.print(F(" HR:"));if(valida)lcd.print(hr,1);else lcd.print(F("NA"));
  lcd.setCursor(0,3);lcd.print(F("SD:OK "));lcd.print(radioIncierta?F("RADIO ERR"):F("RADIO LOG"));
}
void setup(){
  Serial.begin(115200);LA66.begin(9600);LA66.listen();Wire.begin();lcd.init();lcd.backlight();
  lcd.print(F("UNSA SEN66 9H"));
  rtcOK=rtc.begin();if(!rtcOK||rtc.lostPower()){detener("RTC NO VALIDADO");return;}
  reloj=rtc.now().unixtime();
  if(reloj<946684800UL||reloj>4102358399UL){detener("RTC FUERA RANGO");return;}
  pinMode(53,OUTPUT);digitalWrite(53,HIGH);pinMode(PIN_CS_SD,OUTPUT);digitalWrite(PIN_CS_SD,HIGH);SPI.begin();
  sdOK=SD.begin(PIN_CS_SD);if(!sdOK){detener("ERROR SD INIT");return;}
  if(SD.exists(SEG)||SD.exists(MIN)||SD.exists(TX)||SD.exists(UARTLOG)||SD.exists(RUN)){detener("CSV YA EXISTEN");return;}
  if(!crear(SEG,"Fecha,Hora,PM2.5_ug_m3,Temperatura_C,Humedad_pct,Valida,Estado")||
     !crear(MIN,"Fecha,Minuto,PM2.5_prom_ug_m3,Temperatura_prom_C,Humedad_prom_pct,N_validas")||
     !crear(TX,"Fecha_evento,Hora_evento,ID_Paquete,N_Muestras_Validas,N_Minutos_Validos,Payload_HEX,Aceptado,TX_Done,ACK,Evento,Detalle,PM2.5_prom_ug_m3,Temperatura_prom_C,Humedad_prom_pct")||
     !crear(UARTLOG,"Fecha,Hora,Millis,ID_Paquete,Direccion,Linea")||
     !crear(RUN,"Fecha,Hora,Inicio_RTC,Fin_RTC,Evento,Detalle")){detener("ERROR CSV INIT");return;}
  sen66.begin(Wire,SEN66_I2C_ADDR_6B);
  if(sen66.deviceReset()){abortar("ERROR RESET SEN66");return;}delay(1200);
  if(sen66.startContinuousMeasurement()){abortar("ERROR START SEN66");return;}
  reloj=rtc.now().unixtime();referenciaRTC=reloj;referenciaMs=millis();
  inicio=INICIO_FIJO?(reloj/86400UL)*86400UL+HORA_INICIO*3600UL+MINUTO_INICIO*60UL:((reloj/VENTANA_S)+1UL)*VENTANA_S;
  fin=inicio+DURACION_MIN*60UL;siguiente=inicio;ultimoCierre=inicio;
  eventoRun("PLAN",UPLINK_CONFIRMADO?"V3-9H; RTC local UTC-5; confirmado; FPort 2; muestras 2 decimales":"V3-9H; RTC local UTC-5; no confirmado; FPort 2; muestras 2 decimales");
  if(inicio%VENTANA_S || DURACION_MIN%VENTANA_MIN || reloj>=inicio){abortar("HORA DE INICIO INVALIDA O PASADA");return;}
  Serial.println(F("RTC local: verificar fecha/hora y red LA66 antes de prueba. No se ejecuta JOIN automatico."));
}
void loop(){
  if(terminado)return;
  recibirRadio();if(terminado)return;
  if(millis()-ultimaConsulta>=100UL){
    ultimaConsulta=millis();uint32_t nuevo=rtc.now().unixtime();
    int64_t diferencia=(int64_t)nuevo-(int64_t)referenciaRTC-(int64_t)((millis()-referenciaMs)/1000UL);
    if(nuevo<reloj||diferencia>3||diferencia< -3||rtc.lostPower()){abortar("RTC INCONSISTENTE");return;}reloj=nuevo;
  }
  if(!iniciado){if(reloj<inicio){actualizarLCD();return;}iniciado=true;eventoRun("INICIO","Inicio de ventanas");}
  // Un registro por segundo programado. Atrasos quedan como NA; nunca repetir una lectura.
  uint32_t hasta=reloj<fin?reloj:fin-1UL;
  if(!cerrando && siguiente==ultimoCierre+60UL && reloj>=siguiente){
    cerrarMinuto(siguiente);ultimoCierre=siguiente;
  }
  if(!cerrando&&hasta>=siguiente){
    if(hasta-siguiente>120UL){abortar("ATRASO MAYOR 120S");return;}
    while(!terminado&&siguiente<=hasta){
      if(siguiente<reloj){valida=false;guardarSeg(siguiente,"SEGUNDO_OMITIDO");}else leerSensor();
      siguiente++;
      if(!terminado&&siguiente==ultimoCierre+60UL&&reloj>=siguiente){cerrarMinuto(siguiente);ultimoCierre=siguiente;}
      recibirRadio();
    }
  }
  if(terminado)return;
  gestionarRadio();if(terminado)return;
  if(siguiente>=fin && ultimoCierre>=fin && reloj>=fin){
    if(!cerrando){cerrando=true;cierreMs=millis();eventoRun("FIN_ADQUISICION","Fin de intervalos programados");}
    if(millis()-cierreMs>=90000UL){if(hayActivo)finalizarRadio("TIMEOUT_CIERRE");if(hayPendiente){logTX(pendiente,-1,0,-1,"FINAL_NO_ENVIADO","Cierre");hayPendiente=false;}}
    if(!hayActivo&&!hayPendiente&&!terminado){eventoRun("FIN","Cierre completo de registros");if(!terminado){terminado=true;lcd.clear();lcd.print(F("PRUEBA TERMINADA"));}}
  }else actualizarLCD();
}
