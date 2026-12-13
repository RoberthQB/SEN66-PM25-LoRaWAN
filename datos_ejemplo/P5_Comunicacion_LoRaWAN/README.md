# P5 – Evaluación de la comunicación LoRaWAN

## 1. Descripción

Esta carpeta contiene los registros utilizados para el análisis de la comunicación LoRaWAN del sistema de monitoreo de PM2.5 basado en el sensor SEN66 y el módulo Dragino LA66.

## 2. Condiciones de evaluación

| Parámetro | Descripción |
|---|---|
| Punto | P5 – Avenida Ejército |
| Ubicación | Arequipa, Perú |
| Fecha | 05/12/2026 |
| Horario | 06:00–21:00 |
| Duración | 15 h |
| Referencia horaria local | UTC-5 |
| Intervalo de adquisición programado | 1 s |
| Promedio local | 1 min |
| Ventana de transmisión | 10 min |
| Ventanas programadas | 90 |
| Plataforma de recepción | The Things Network (TTN) |
| Longitud del payload | 11 bytes |
| FPort | 2 |

## 3. Archivos disponibles

| Archivo | Descripción |
|---|---|
| [PM25SEG_2026-12-05_AV_EJERCITO.csv](PM25SEG_2026-12-05_AV_EJERCITO.csv) | Registros individuales de PM2.5, temperatura, humedad relativa y validez. |
| [PM25MIN_2026-12-05_AV_EJERCITO.csv](PM25MIN_2026-12-05_AV_EJERCITO.csv) | Promedios por minuto y número de muestras válidas. |
| [LORA_TX_2026-12-05_AV_EJERCITO.csv](LORA_TX_2026-12-05_AV_EJERCITO.csv) | Identificadores y estados de transmisión registrados. |
| [TTN_UPLINKS_AV_EJERCITO_2026-12-05.csv](TTN_UPLINKS_AV_EJERCITO_2026-12-05.csv) | Registros de recepción, payload y parámetros de señal. |
| [UART_2026-12-05_AV_EJERCITO.csv](UART_2026-12-05_AV_EJERCITO.csv) | Registros de comunicación serial con el LA66. |
| [RUN_2026-12-05_AV_EJERCITO.csv](RUN_2026-12-05_AV_EJERCITO.csv) | Registros de planificación, inicio y finalización. |
| [Calculos_PDR_P5.xlsx](Calculos_PDR_P5.xlsx) | Validación, conciliación y cálculo de indicadores. |

## 4. Procesamiento de datos

El procesamiento se realiza mediante [Procesar_P5.py](../../codigo/Procesar_P5.py). Comprende la verificación de marcas temporales, registros válidos, faltantes y duplicados, validación de promedios por minuto, cálculo de promedios de diez minutos, decodificación y conciliación de paquetes, validación de UART y RUN, y cálculo de los indicadores de disponibilidad, PDR, RSSI y SNR.

Los resultados se encuentran en [resultados_P5](resultados_P5/).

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
| Solicitudes registradas | 90 |
| Solicitudes aceptadas | 90 |
| Solicitudes rechazadas | 0 |
| Paquetes con TX Done registrado | 90 |
| Estados ACK no determinados | 90 |
| Recepciones únicas conciliadas | 90 |
| Payloads con promedios coincidentes | 88 |
| Disponibilidad de datos (%) | 99,9981 |
| PDR según registros (%) | 100 |
| Recepción respecto a ventanas programadas (%) | 100 |

### 5.1. Disponibilidad y comunicación

D (%) = (N_validos / N_esperados) × 100 = (53999 / 54000) × 100 = 99,9981 %

PDR_reg (%) = (N_RX_TX / N_TX) × 100 = (90 / 90) × 100 = 100 %

Rp (%) = (N_RX / Np) × 100 = (90 / 90) × 100 = 100 %

N_TX es el número de paquetes con TX Done registrado; N_RX_TX es el número de identificadores únicos recibidos conciliados con dichos paquetes; N_RX es el número de identificadores únicos recibidos correspondientes a las ventanas programadas y Np es el número de ventanas programadas.

### 5.2. Parámetros de recepción

| Variable | Promedio | Mínimo | Máximo | Desv. est. muestral |
|---|---:|---:|---:|---:|
| RSSI (dBm) | -56,93 | -66,00 | -48,00 | 5,54 |
| SNR (dB) | 9,99 | 7,50 | 12,50 | 1,62 |

## 6. Estructura del payload

| Bytes | Variable | Codificación |
|---|---|---|
| 1–2 | PM2.5 promedio | Entero de 16 bits sin signo, escala ×10 |
| 3–4 | Temperatura promedio | Entero de 16 bits con signo, escala ×10 |
| 5–6 | Humedad relativa promedio | Entero de 16 bits sin signo, escala ×10 |
| 7 | Minutos válidos | Entero de 8 bits sin signo |
| 8–11 | ID del paquete | Entero de 32 bits sin signo |
| **Total** | | **11 bytes** |

Los campos de varios bytes utilizan el orden big endian. La decodificación se realiza mediante [Decoder_TTN.js](../../codigo/Decoder_TTN.js).

## 7. Trazabilidad de los registros

Los 90 paquetes presentan coincidencia entre los payloads hexadecimales y los contadores de trama de UART y TTN. El archivo UART disponible no contiene consultas CFS registradas y la columna ACK de LORA_TX contiene NA en las 90 ventanas.

Los promedios codificados coinciden en 268 de los 270 valores ambientales y en 88 de los 90 paquetes. Se identificaron diferencias de 0,1 µg/m³ en PM2.5 (15:20) y de 0,1 puntos porcentuales en humedad relativa (17:40). Se conservan en CONCILIACION.csv sin modificar los datos de entrada. Su causa exacta no ha sido determinada.

Los indicadores corresponden a la conciliación de los archivos CSV disponibles. Los identificadores de los registros de P5 corresponden al inicio de las ventanas; el firmware publicado genera el identificador al cierre. La hora efectiva de transmisión, la procedencia de los eventos originales y la correspondencia exacta del firmware ejecutado requieren confirmación documental independiente. Los estados ACK no determinados no se interpretan como confirmaciones ni como paquetes perdidos.

Los archivos anteriores se conservan en [historico](historico/).

## 8. Relación con el artículo

Los resultados corresponden al punto P5, presentado en la sección 4.3, Evaluación de la comunicación LoRaWAN.
