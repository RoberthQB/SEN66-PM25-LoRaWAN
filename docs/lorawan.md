
# Comunicación LoRaWAN del sistema SEN66

## 1. Descripción

El sistema utiliza el módulo Dragino LA66 LoRaWAN Shield para transmitir los promedios de PM2.5, temperatura y humedad relativa hacia The Things Network (TTN).

El Arduino Mega 2560 procesa las mediciones y gestiona la comunicación con el LA66 mediante comandos AT.

## 2. Arquitectura de comunicación

SEN66 → Arduino Mega 2560 → Dragino LA66 → Gateway LPS8N → TTN

El Arduino calcula los promedios correspondientes a ventanas completas de diez minutos y prepara los paquetes de datos para su transmisión.

## 3. Parámetros de comunicación

| Parámetro | Configuración |
|---|---|
| Módulo LoRaWAN | Dragino LA66 |
| Interfaz | UART |
| Velocidad UART | 9600 baudios |
| Intervalo programado | 10 min |
| FPort | 2 |
| Longitud del payload | 11 bytes |
| Tipo de envío predeterminado | No confirmado |
| Plataforma de recepción | The Things Network |

El firmware permite seleccionar el tipo de envío mediante el parámetro UPLINK_CONFIRMADO.

La configuración predeterminada del firmware disponible utiliza mensajes no confirmados.

Los registros CSV utilizados en P5 contienen estados de confirmación ACK. Por tanto, deben distinguirse de la configuración predeterminada del firmware reconstruido.

Las credenciales y claves privadas de acceso a la red no se incluyen en el repositorio.

## 4. Estructura de los paquetes

| Bytes | Variable |
|---|---|
| 1–2 | Concentración promedio de PM2.5 |
| 3–4 | Temperatura promedio |
| 5–6 | Humedad relativa promedio |
| 7 | Número de minutos válidos |
| 8–11 | Identificador del paquete |

Los promedios ambientales se representan mediante valores enteros escalados por un factor de 10.

El identificador corresponde al cierre de la ventana temporal de diez minutos.

La decodificación se realiza mediante [Decoder_TTN.js](../codigo/Decoder_TTN.js).

## 5. Registro de la comunicación

El firmware disponible registra los eventos de comunicación en LORA_TX.CSV y UART.CSV.

Se distinguen los siguientes estados:

| Estado | Descripción |
|---|---|
| Solicitud | Petición de transmisión al LA66. |
| Aceptado | Comando aceptado por el módulo. |
| TX Done | Evento local de transmisión registrado. |
| ACK | Estado de confirmación, cuando corresponde. |
| RX | Mensaje recibido según los registros de TTN. |

La aceptación de un comando no implica necesariamente la recepción del paquete en TTN.

## 6. Indicadores de comunicación


### 6.1. PDR según registros

PDR_reg (%) = (N_RX_TX / N_TX) × 100

Donde:

- N_TX: número de paquetes con TX Done registrado.
- N_RX_TX: número de mensajes únicos recibidos cuyos
  identificadores coinciden con dichos paquetes.

### 6.2. Recepción respecto a ventanas programadas

Rp (%) = (N_RX / Np) × 100

Donde:

- N_RX: número de identificadores únicos recibidos
  correspondientes a las ventanas programadas.
- Np: número total de ventanas programadas.

### 6.3. Parámetros de señal

- RSSI: intensidad de señal recibida, expresada en dBm.
- SNR: relación señal a ruido, expresada en dB.

Se calculan el promedio, mínimo, máximo y desviación estándar muestral de los registros disponibles.

## 7. Evaluación de P5

| Parámetro | Resultado |
|---|---:|
| Duración (h) | 9 |
| Ventanas programadas | 54 |
| Solicitudes aceptadas | 51 |
| Solicitudes rechazadas | 3 |
| Paquetes con TX Done registrado | 51 |
| Recepciones únicas conciliadas | 51 |
| PDR según registros (%) | 100 |
| Recepción respecto a ventanas programadas (%) | 94,44 |

| Variable | Promedio | Mínimo | Máximo | Desv. est. |
|---|---:|---:|---:|---:|
| RSSI (dBm) | -55,82 | -65,40 | -48,40 | 4,82 |
| SNR (dB) | 9,90 | 7,50 | 12,20 | 1,36 |

Los cálculos se realizan mediante [Procesar_P5.py](../codigo/Procesar_P5.py).

Los registros se encuentran en [P5_Comunicacion_LoRaWAN](../datos_ejemplo/P5_Comunicacion_LoRaWAN/).

## 8. Alcance de la evaluación

Los indicadores corresponden a la conciliación de los archivos CSV disponibles.

El evento TX Done constituye un estado local registrado y no una verificación independiente de las emisiones de radiofrecuencia.

La correspondencia entre los registros de comunicación, el nodo físico y el firmware utilizado durante la jornada original requiere confirmación documental.
