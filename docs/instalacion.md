# Instalación y puesta en funcionamiento

## 1. Requisitos

El sistema se desarrolló utilizando Arduino Mega 2560, Arduino IDE y el sensor Sensirion SEN66.

Para la reproducción de los cálculos de P5 se requiere Python 3.

La documentación de los componentes se encuentra en [componentes.md](componentes.md).

## 2. Bibliotecas de Arduino

El firmware incluye las siguientes bibliotecas:

- Wire.h
- SPI.h
- SD.h
- SoftwareSerial.h
- SensirionI2cSen66.h
- LiquidCrystal_I2C.h
- RTClib.h
- math.h y string.h

Las versiones de las bibliotecas utilizadas deben documentarse durante las pruebas de compilación.

## 3. Firmware

El programa disponible es [Monitoreo_SEN66_LA66_15H_10MIN.ino](../codigo/Monitoreo_SEN66_LA66_15H_10MIN.ino).

La placa objetivo es Arduino Mega 2560.

La compilación y la verificación física requieren las bibliotecas correspondientes y supervisión técnica.

## 4. Configuración temporal

| Parámetro | Valor |
|---|---|
| Duración | 900 min (15 h) |
| Inicio | Al finalizar la inicialización |
| Finalización | Según el tiempo transcurrido programado |
| Adquisición nominal | 1 s |
| Promedio local | 1 min |
| Ventana LoRaWAN | 10 min |
| Ventanas nominales | 90 |

El firmware utiliza millis() para controlar la duración y el RTC DS3231 para las etiquetas de fecha y hora.

El horario 06:00–21:00 corresponde a los datos de P5, no a una hora fija de inicio del firmware.

## 5. Comunicación LoRaWAN

La documentación de los parámetros y la estructura de los paquetes se encuentra en [lorawan.md](lorawan.md).

El decodificador de los registros actuales es [Decoder_TTN.js](../codigo/Decoder_TTN.js), de 11 bytes y FPort 2.

## 6. Procesamiento de P5

El programa [Procesar_P5.py](../codigo/Procesar_P5.py) utiliza exclusivamente bibliotecas estándar de Python.

Los seis CSV se encuentran en [P5_Comunicacion_LoRaWAN](../datos_ejemplo/P5_Comunicacion_LoRaWAN/).

Desde la carpeta principal del repositorio, abrir una terminal y ejecutar:

```powershell
python codigo/Procesar_P5.py
```

Si se dispone del script y los seis CSV en una misma carpeta, abrir dicha carpeta y ejecutar:

```powershell
python Procesar_P5.py
```

También puede especificarse la carpeta de entrada y la de salida:

```powershell
python codigo/Procesar_P5.py --datos "ruta/a/P5_Comunicacion_LoRaWAN" --salida "ruta/a/resultados_P5"
```

Si no se indica --salida, el programa genera resultados_P5 dentro de la carpeta de datos.

Para consultar los argumentos disponibles, ejecutar:

```powershell
python codigo/Procesar_P5.py --help
```

## 7. Archivos generados

- VALIDACION.csv
- CONCILIACION.csv
- PDR.csv
- ESTADISTICAS.csv
- TTN_DECODIFICADO.csv
- UART_VALIDACION.csv
- RUN_VALIDACION.csv
- FUENTES.csv

Los archivos publicados se encuentran en [resultados_P5](../datos_ejemplo/P5_Comunicacion_LoRaWAN/resultados_P5/).

El [Excel de cálculos](../datos_ejemplo/P5_Comunicacion_LoRaWAN/Calculos_PDR_P5.xlsx) es un archivo complementario y no se genera automáticamente mediante este script.

## 8. Consideraciones

La reproducción de los cálculos puede realizarse independientemente del funcionamiento del nodo físico.

El procesamiento no modifica los seis CSV de entrada.

La versión del firmware publicada no constituye por sí sola prueba de la versión ejecutada durante la jornada de monitoreo.

Las pruebas físicas, la compilación y la verificación del montaje deben realizarse bajo supervisión técnica.
