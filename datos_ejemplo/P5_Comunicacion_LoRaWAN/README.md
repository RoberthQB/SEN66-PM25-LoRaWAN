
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
| Fecha | 18/11/2026 |
| Horario | 07:30–16:30 |
| Duración | 9 h |
| Intervalo de registro local | 1 s |
| Promedio local | 1 min |
| Intervalo de transmisión | 10 min |
| Ventanas programadas | 54 |
| Plataforma de recepción | The Things Network (TTN) |
| Longitud del payload | 11 bytes |
| FPort | 2 |

## 3. Archivos disponibles

| Archivo | Descripción |
|---|---|
| PM25SEG_AV_EJERCITO_18-11-2026.csv | Registros con intervalos de 1 s. |
| PM25MIN_AV_EJERCITO_18-11-2026.csv | Promedios por minuto. |
| LORA_TX_AV_EJERCITO_18-11-2026.csv | Registros de solicitudes y estados de transmisión. |
| TTN_UPLINKS_AV_EJERCITO_18-11-2026.csv | Registros de recepción y parámetros de señal. |
| Calculos_PDR_P5.xlsx | Validación, conciliación y cálculo de indicadores. |

## 4. Procesamiento de datos

El procesamiento se realiza mediante el programa
[Procesar_P5.py](../../codigo/Procesar_P5.py).

Se consideran los siguientes procedimientos:

- Verificación de las marcas temporales.
- Cálculo de promedios por minuto.
- Cálculo de promedios de 10 minutos.
- Decodificación de los paquetes.
- Conciliación de los identificadores de transmisión y recepción.
- Cálculo del PDR y estadísticas de RSSI y SNR.

## 5. Resultados

| Indicador | Resultado |
|---|---:|
| Registros por segundo | 32400 |
| Registros por minuto | 540 |
| Ventanas programadas | 54 |
| Solicitudes aceptadas registradas | 51 |
| Solicitudes rechazadas registradas | 3 |
| Transmisiones con TX Done registrado | 51 |
| Mensajes únicos recibidos según CSV | 51 |
| PDR según registros (%) | 100 |
| Ventanas con recepción registrada (%) | 94,44 |

### 5.1. Tasa de entrega de paquetes

PDR_reg (%) = (N_RX / N_TX) × 100

PDR_reg = (51 / 51) × 100 = 100 %

### 5.2. Recepción respecto a ventanas programadas

Rp (%) = (N_RX / Np) × 100

Rp = (51 / 54) × 100 = 94,44 %

### 5.3. Parámetros de recepción

| Variable | Promedio | Mínimo | Máximo | Desv. est. |
|---|---:|---:|---:|---:|
| RSSI (dBm) | -55,82 | -65,40 | -48,40 | 4,82 |
| SNR (dB) | 9,90 | 7,50 | 12,20 | 1,36 |

## 6. Estructura del payload

| Bytes | Variable |
|---|---|
| 1–2 | PM2.5 |
| 3–4 | Temperatura |
| 5–6 | Humedad relativa |
| 7 | Minutos válidos |
| 8–11 | Identificador del paquete |

La decodificación se realiza mediante
[Decoder_TTN.js](../../codigo/Decoder_TTN.js).

## 7. Trazabilidad de los registros

Los indicadores corresponden a la conciliación de
los archivos CSV disponibles.

Las entregas anteriores se conservan en la carpeta
historico. La procedencia de las lecturas individuales
y de los eventos de comunicación requiere confirmación
mediante los registros originales.

El firmware disponible corresponde a una reconstrucción
del programa y no a una copia verificada del código
utilizado durante la jornada de monitoreo.

## 8. Relación con el artículo

Los resultados corresponden al punto P5, presentado
en la sección 4.3, Evaluación de la comunicación LoRaWAN.
