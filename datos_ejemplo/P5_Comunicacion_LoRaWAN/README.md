# P5 – Evaluación de la comunicación LoRaWAN

## 1. Descripción

Esta carpeta contiene los registros utilizados para
el análisis de la comunicación LoRaWAN del sistema
de monitoreo de PM2.5 basado en el sensor SEN66
y el módulo Dragino LA66.

## 2. Condiciones de evaluación

| Parámetro | Descripción |
|---|---|
| Punto | P5 – Avenida Ejército |
| Ubicación | Arequipa, Perú |
| Fecha | 05/12/2026 |
| Horario | 06:00–21:00 |
| Duración | 15 h |
| Zona horaria local | UTC-5 |
| Intervalo de registro local | 1 s |
| Promedio local | 1 min |
| Intervalo de transmisión | 10 min |
| Ventanas programadas | 90 |
| Plataforma de recepción | The Things Network (TTN) |
| Longitud del payload | 11 bytes |
| FPort | 2 |

## 3. Archivos disponibles

| Archivo | Descripción |
|---|---|
| [PM25SEG_2026-12-05_AV_EJERCITO.csv](PM25SEG_2026-12-05_AV_EJERCITO.csv) | Registros individuales de PM2.5, temperatura, humedad relativa y validez. |
| [PM25MIN_2026-12-05_AV_EJERCITO.csv](PM25MIN_2026-12-05_AV_EJERCITO.csv) | Promedios por minuto y número de muestras válidas. |
| [LORA_TX_2026-12-05_AV_EJERCITO.csv](LORA_TX_2026-12-05_AV_EJERCITO.csv) | Registros de solicitudes y estados de transmisión. |
| [TTN_UPLINKS_AV_EJERCITO_2026-12-05.csv](TTN_UPLINKS_AV_EJERCITO_2026-12-05.csv) | Registros de recepción, payload y parámetros de señal. |
| [UART_2026-12-05_AV_EJERCITO.csv](UART_2026-12-05_AV_EJERCITO.csv) | Registros de comunicación serial con el módulo LA66. |
| [RUN_2026-12-05_AV_EJERCITO.csv](RUN_2026-12-05_AV_EJERCITO.csv) | Registros de planificación, inicio y finalización. |
| [Calculos_PDR_P5.xlsx](Calculos_PDR_P5.xlsx) | Validación, conciliación y cálculo de indicadores. |

## 4. Procesamiento de datos

El procesamiento se realiza mediante el programa
[Procesar_P5.py](../../codigo/Procesar_P5.py).

Los procedimientos comprenden:

- Verificación de marcas temporales.
- Identificación de registros válidos, faltantes y duplicados.
- Validación de los promedios por minuto.
- Cálculo de promedios de diez minutos.
- Decodificación de los paquetes LoRaWAN.
- Conciliación de los identificadores de transmisión y recepción.
- Validación de los registros UART y RUN.
- Cálculo de disponibilidad y PDR.
- Cálculo de estadísticas de RSSI y SNR.

Los resultados se encuentran en la carpeta
[resultados_P5](resultados_P5/).

## 5. Resultados

| Indicador | Resultado |
|---|---:|
| Registros individuales esperados | 54000 |
| Registros individuales disponibles | 54000 |
| Registros válidos | 53999 |
| Registros inválidos | 1 |
| Registros faltantes | 0 |
| Registros duplicados | 0 |
| Registros por minuto | 900 |
| Promedios por minuto coincidentes | 900 |
| Ventanas programadas | 90 |
| Solicitudes de transmisión registradas | 90 |
| Solicitudes aceptadas | 90 |
| Solicitudes rechazadas | 0 |
| Transmisiones con TX Done registrado | 90 |
| Estados ACK no determinados | 90 |
| Recepciones únicas conciliadas | 90 |
| Payloads con promedios coincidentes | 88 |
| Disponibilidad (%) | 99,9981 |
| PDR según registros (%) | 100 |
| Ventanas con recepción registrada (%) | 100 |

### 5.1. Disponibilidad de datos

D (%) = (N_validos / N_esperados) × 100

D = (53999 / 54000) × 100 = 99,9981 %

### 5.2. Tasa de entrega de paquetes

PDR_reg (%) = (N_RX_TX / N_TX) × 100

Donde:

- N_RX_TX: paquetes únicos recibidos y conciliados con TX Done.
- N_TX: paquetes con TX Done registrado.

PDR_reg = (90 / 90) × 100 = 100 %

### 5.3. Recepción respecto a ventanas programadas

Rp (%) = (N_RX / Np) × 100

Rp = (90 / 90) × 100 = 100 %

### 5.4. Parámetros de recepción

| Variable | Promedio | Mínimo | Máximo | Desv. est. muestral |
|---|---:|---:|---:|---:|
| RSSI (dBm) | -56,93 | -66,00 | -48,00 | 5,54 |
| SNR (dB) | 9,99 | 7,50 | 12,50 | 1,62 |

## 6. Estructura del payload

| Bytes | Variable | Codificación |
|---|---|---|
| 1–2 | PM2.5 | Entero sin signo, escala ×10 |
| 3–4 | Temperatura | Entero con signo, escala ×10 |
| 5–6 | Humedad relativa | Entero sin signo, escala ×10 |
| 7 | Minutos válidos | Entero sin signo |
| 8–11 | Identificador del paquete | Entero sin signo de 32 bits |

Los valores se almacenan en formato big endian.

La decodificación se realiza mediante
[Decoder_TTN.js](../../codigo/Decoder_TTN.js).

## 7. Trazabilidad de los registros

La conciliación de los registros UART y TTN presentó
coincidencia en los payloads hexadecimales y los
contadores de trama de los 90 paquetes.

Los promedios decodificados coincidieron con los
valores recalculados en 88 de los 90 paquetes.
Las dos diferencias identificadas se encuentran
registradas en CONCILIACION.csv.

Los identificadores temporales corresponden al
inicio de las ventanas según los CSV disponibles.
La hora efectiva de transmisión requiere la
verificación de los eventos originales.

Los estados ACK no determinados se mantienen
separados de los indicadores de recepción.

Los indicadores corresponden a la conciliación de
los CSV disponibles. La procedencia de los registros
y la versión del firmware ejecutada durante la
evaluación requieren confirmación independiente.

Las versiones anteriores de los datos y cálculos
se conservan en la carpeta [historico](historico/).

## 8. Relación con el artículo

Los resultados corresponden al punto P5, presentado
en la sección 4.3, Evaluación de la comunicación LoRaWAN.
