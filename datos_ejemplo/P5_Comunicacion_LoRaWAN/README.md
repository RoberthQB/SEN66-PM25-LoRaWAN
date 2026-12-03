# P5 – Evaluación de la comunicación LoRaWAN

## 1. Descripción

Esta carpeta contiene los registros disponibles para el análisis de la comunicación LoRaWAN del sistema de monitoreo de PM2.5 basado en el sensor SEN66 y el módulo Dragino LA66.

El punto P5 corresponde a la avenida Ejército, ubicada en Arequipa, Perú.

La evaluación considera los mensajes registrados en The Things Network (TTN), su distribución temporal y el cálculo preliminar de la tasa de entrega de paquetes (Packet Delivery Ratio, PDR).

## 2. Condiciones de evaluación

| Parámetro | Descripción |
|---|---|
| Punto de monitoreo | P5 – Avenida Ejército |
| Ubicación | Arequipa, Perú |
| Fecha | 18 de noviembre de 2026 |
| Periodo considerado | 07:30–16:30 |
| Duración | 9 horas |
| Intervalo programado | 10 minutos |
| Plataforma de comunicación | LoRaWAN |
| Módulo | Dragino LA66 |
| Plataforma de recepción | The Things Network (TTN) |
| Mensajes presentes en el CSV | 54 |
| Primer registro | 07:40 |
| Último registro | 16:30 |

## 3. Archivos disponibles

### TTN_AV_EJERCITO_2026-11-18.csv

Contiene 54 registros de mensajes de aplicación con fecha, hora, identificador del dispositivo, puerto de comunicación, carga útil y valores decodificados de PM2.5, temperatura y humedad relativa.

Cada registro incluye los siguientes campos:

| Campo | Descripción |
|---|---|
| `time_utc` | Fecha y hora del registro en UTC |
| `fecha_local` | Fecha local |
| `hora_local` | Hora local |
| `end_device_id` | Identificador del dispositivo |
| `application_id` | Identificador de la aplicación TTN |
| `f_port` | Puerto LoRaWAN |
| `frm_payload` | Paquete de datos codificado |
| `pm25_ug_m3` | Concentración de PM2.5 en µg/m³ |
| `temperature_c` | Temperatura en °C |
| `humidity_percent` | Humedad relativa en % |
| `valid_samples` | Campo de muestras válidas según la decodificación del archivo |

### Calculo_PDR_P5_Av_Ejercito_preliminar.xlsx

Contiene la organización de los mensajes, la revisión de los intervalos de recepción y el cálculo preliminar de la tasa de entrega de paquetes.

## 4. Evaluación del PDR

La tasa de entrega de paquetes se expresa mediante:

**PDR (%) = (N_RX / N_TX) × 100**

Donde:

- **N_RX:** número de mensajes únicos recibidos en TTN.
- **N_TX:** número de paquetes efectivamente transmitidos por el nodo.

En el CSV se identificaron 54 mensajes.

Para el análisis preliminar se consideraron 55 transmisiones, incluyendo una posible transmisión inicial a las 07:30.

**PDR preliminar = (54 / 55) × 100 = 98,18 %**

El número de 55 transmisiones constituye un supuesto pendiente de contrastar con el registro del módulo LA66. Por tanto, el porcentaje calculado no representa todavía un PDR experimental verificado.

## 5. Observaciones sobre los registros

Los 54 mensajes presentan intervalos consecutivos de 10 minutos entre las 07:40 y las 16:30.

El archivo disponible contiene un identificador de aplicación con la denominación `simu-monitoreo-pm25`, por lo que debe verificarse la procedencia de los mensajes antes de clasificarlos como transmisiones realizadas por el nodo físico.

Asimismo, la estructura de los datos decodificados debe comprobarse frente a la versión del programa Arduino utilizada durante la prueba.

## 6. Relación con el proyecto

Estos archivos forman parte de la evaluación del sistema descrito en el artículo:

**Desarrollo y evaluación de un sistema de bajo costo para la medición de PM2.5 basado en el sensor SEN66.**

La evaluación de la comunicación LoRaWAN corresponde al punto P5, presentado en la sección 5.3 del artículo.
