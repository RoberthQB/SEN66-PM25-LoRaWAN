
# Instalación y puesta en funcionamiento

## 1. Requisitos

El sistema se desarrolló utilizando Arduino Mega 2560, Arduino IDE y el sensor Sensirion SEN66.

La documentación de los componentes se encuentra en [componentes.md](componentes.md).

## 2. Bibliotecas de Arduino

El firmware utiliza las siguientes bibliotecas:

- Wire.h
- SPI.h
- SD.h
- SoftwareSerial.h
- SensirionI2cSen66.h
- LiquidCrystal_I2C.h
- RTClib.h

Las versiones de las bibliotecas utilizadas deben documentarse durante las pruebas de compilación.

## 3. Firmware

El programa disponible es [Monitoreo_SEN66_LA66_9H.ino](../codigo/Monitoreo_SEN66_LA66_9H.ino).

La placa seleccionada para la compilación es Arduino Mega 2560.

## 4. Configuración temporal

| Parámetro | Valor |
|---|---|
| Duración | 540 min |
| Inicio programado | 07:30 |
| Finalización programada | 16:30 |
| Adquisición | 1 s |
| Promedio local | 1 min |
| Ventana LoRaWAN | 10 min |

El programa comprueba el estado del reloj DS3231 y registra las incidencias temporales detectadas.

## 5. Comunicación LoRaWAN

La documentación de los parámetros de comunicación y la estructura de los paquetes se encuentra en [lorawan.md](lorawan.md).

El decoder correspondiente al firmware disponible es [Decoder_TTN.js](../codigo/Decoder_TTN.js).

## 6. Procesamiento de P5

El programa [Procesar_P5.py](../codigo/Procesar_P5.py) permite procesar los cuatro archivos CSV utilizados en el análisis de la comunicación LoRaWAN.

Para su ejecución se requiere Python 3.

El programa utiliza bibliotecas estándar de Python y no requiere instalar paquetes externos.

Los cuatro archivos de entrada pueden colocarse junto al script para ejecutar:

    python Procesar_P5.py

También pueden indicarse mediante los argumentos --seg, --min, --tx y --rx.

Los resultados se almacenan en la carpeta resultados_P5.

## 7. Archivos generados

- VALIDACION.csv
- CONCILIACION.csv
- PDR.csv
- ESTADISTICAS.csv
- TTN_DECODIFICADO.csv
- FUENTES.csv

## 8. Consideraciones

El firmware disponible corresponde a una reconstrucción del programa.

Las pruebas físicas deben realizarse bajo supervisión técnica, previa verificación del montaje y de las especificaciones de los componentes.

La reproducción de los cálculos mediante Python puede realizarse independientemente del funcionamiento del nodo físico.
