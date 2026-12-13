# Código fuente del sistema de monitoreo PM2.5 con SEN66 y LoRaWAN

## 1. Descripción general

Esta carpeta contiene el código fuente del sistema de monitoreo de material particulado fino (PM2.5), basado en el sensor Sensirion SEN66 y la plataforma Arduino Mega 2560. El sistema incorpora un reloj DS3231, una tarjeta microSD, una pantalla LCD de 20×4 y un módulo Dragino LA66 para la comunicación LoRaWAN.

## 2. Archivos principales

| Archivo | Descripción |
|---|---|
| [Monitoreo_SEN66_LA66_15H_10MIN.ino](Monitoreo_SEN66_LA66_15H_10MIN.ino) | Programa de adquisición, almacenamiento y comunicación durante 15 horas. |
| [Decoder_TTN.js](Decoder_TTN.js) | Decodificador JavaScript de 11 bytes para FPort 2. |
| [Procesar_P5.py](Procesar_P5.py) | Validación y procesamiento de los seis archivos CSV de P5. |

## 3. Funcionamiento del programa

El firmware inicializa el sensor y los módulos, registra las lecturas aproximadamente cada segundo, calcula promedios por minuto y acumula las muestras válidas en ventanas de diez minutos. Codifica los promedios de PM2.5, temperatura y humedad relativa junto con el número de minutos válidos y el identificador temporal. Registra los estados finales de transmisión y los eventos UART y RUN. El tiempo de adquisición se controla mediante millis() y la fecha y hora mediante el RTC DS3231.

## 4. Archivos generados en la tarjeta microSD

| Archivo | Descripción |
|---|---|
| PM25SEG.CSV | Registros individuales de las mediciones y su validez. |
| PM25MIN.CSV | Promedios por minuto y número de muestras válidas. |
| LORA_TX.CSV | Identificadores, estados finales e incidencias de transmisión. |
| UART.CSV | Comandos y respuestas del LA66. |
| RUN.CSV | Eventos de ejecución. |

Los promedios de diez minutos se calculan a partir de las sumas de las muestras válidas, sin redondear primero los promedios por minuto. El archivo LORA_TX registra el promedio de PM2.5 y los estados finales por identificador. No se genera PDR.CSV en el Arduino.

## 5. Comunicación LoRaWAN

La versión disponible solicita uplinks confirmados y consulta el estado de confirmación. Se distinguen los estados de aceptación del comando, TX Done y ACK. El identificador se genera a partir del RTC al cerrar la ventana.

| Bytes | Variable | Codificación |
|---|---|---|
| 1–2 | PM2.5 promedio | Entero de 16 bits sin signo, escala ×10 |
| 3–4 | Temperatura promedio | Entero de 16 bits con signo, escala ×10 |
| 5–6 | Humedad relativa promedio | Entero de 16 bits sin signo, escala ×10 |
| 7 | Minutos válidos | Entero de 8 bits sin signo |
| 8–11 | ID del paquete | Entero de 32 bits sin signo |
| **Total** | | **11 bytes** |

El decodificador interpreta los campos ambientales dividiendo sus enteros entre diez. Los campos de varios bytes se representan en big endian.

El decoder publicado exige de 1 a 10 minutos válidos, PM2.5 codificado no superior a 60000 y un identificador múltiplo de 600 segundos. Estas restricciones son compatibles con los registros actuales de P5, pero no cubren todas las salidas posibles del firmware de inicio inmediato.

## 6. Procesamiento del PDR

El programa Python concilia los identificadores de los paquetes con TX Done registrado y los mensajes únicos recibidos según el CSV de TTN.

PDR_reg (%) = (N_RX_TX / N_TX) × 100

La ausencia de un estado ACK determinado no se interpreta como pérdida del paquete.

Los datos y resultados se encuentran en [P5_Comunicacion_LoRaWAN](../datos_ejemplo/P5_Comunicacion_LoRaWAN/). El cálculo se complementa con [Calculos_PDR_P5.xlsx](../datos_ejemplo/P5_Comunicacion_LoRaWAN/Calculos_PDR_P5.xlsx).

## 7. Bibliotecas utilizadas

- Wire.h
- SPI.h
- SD.h
- SoftwareSerial.h
- SensirionI2cSen66.h
- LiquidCrystal_I2C.h
- RTClib.h
- math.h y string.h

## 8. Configuración principal

| Parámetro | Configuración |
|---|---|
| Microcontrolador | Arduino Mega 2560 |
| Sensor | Sensirion SEN66 |
| Reloj | DS3231 |
| Pantalla | LCD 20×4 |
| Almacenamiento | microSD |
| Comunicación LoRaWAN | Dragino LA66 |
| Velocidad UART | 9600 baudios |
| Monitor Serie | 115200 baudios |
| Duración | 900 min (15 h) |
| Inicio | Al finalizar la inicialización |
| Adquisición programada | 1 s |
| Promedio local | 1 min |
| Ventana de transmisión | 10 min |
| Ventanas nominales | 90 |
| Puerto LoRaWAN | 2 |

## 9. Reproducción de los cálculos

Se requiere Python 3, sin paquetes externos. Desde la carpeta principal del repositorio:

```powershell
python codigo/Procesar_P5.py
```

Para indicar una carpeta de entrada diferente:

```powershell
python codigo/Procesar_P5.py --datos "ruta/a/P5_Comunicacion_LoRaWAN"
```

Los ocho CSV se generan en resultados_P5, o en la carpeta indicada mediante --salida. La documentación de instalación se encuentra en [instalacion.md](../docs/instalacion.md).

## 10. Aplicación y trazabilidad del código

El código forma parte del proyecto de investigación desarrollado en la Escuela Profesional de Ingeniería Electrónica de la Universidad Nacional de San Agustín de Arequipa.

Los indicadores corresponden a la conciliación de los archivos CSV disponibles. Los identificadores de los registros de P5 corresponden al inicio de las ventanas; el firmware publicado genera el identificador al cierre.

La hora efectiva de transmisión, la procedencia de los eventos originales y la correspondencia exacta del firmware ejecutado requieren confirmación documental independiente.

Las versiones anteriores se conservan en [historico/](historico/).
