# Resultados del procesamiento de P5

Resultados correspondientes al análisis de los
registros del 5 de diciembre de 2026, durante
15 horas de monitoreo en la avenida Ejército.

## Archivos

| Archivo | Descripción |
|---|---|
| [VALIDACION.csv](VALIDACION.csv) | Validación de los promedios por minuto. |
| [CONCILIACION.csv](CONCILIACION.csv) | Conciliación de las ventanas de transmisión y recepción. |
| [PDR.csv](PDR.csv) | Indicadores de disponibilidad y comunicación. |
| [ESTADISTICAS.csv](ESTADISTICAS.csv) | Estadísticas descriptivas de los registros. |
| [TTN_DECODIFICADO.csv](TTN_DECODIFICADO.csv) | Decodificación de los paquetes LoRaWAN. |
| [UART_VALIDACION.csv](UART_VALIDACION.csv) | Validación de los registros UART. |
| [RUN_VALIDACION.csv](RUN_VALIDACION.csv) | Validación de los eventos de ejecución. |
| [FUENTES.csv](FUENTES.csv) | Identificación SHA-256 de los archivos de entrada. |

## Procesamiento

Los resultados se generan mediante el programa
[Procesar_P5.py](../../../codigo/Procesar_P5.py).

Los archivos de entrada se encuentran en la
[carpeta principal de P5](../).
