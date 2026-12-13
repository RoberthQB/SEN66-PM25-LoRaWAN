# Comunicación LoRaWAN del sistema SEN66

## 1. Descripción

El sistema utiliza el módulo Dragino LA66 LoRaWAN Shield para transmitir promedios de PM2.5, temperatura y humedad relativa hacia The Things Network (TTN).

El Arduino Mega 2560 procesa las mediciones y gestiona la comunicación con el LA66 mediante comandos AT.

## 2. Arquitectura de comunicación

SEN66 → Arduino Mega 2560 → Dragino LA66 → Gateway LPS8N → TTN

El Arduino calcula los promedios correspondientes a ventanas completas de diez minutos y prepara los paquetes de datos.

## 3. Parámetros de comunicación

| Parámetro | Configuración |
|---|---|
| Módulo LoRaWAN | Dragino LA66 |
| Interfaz | UART |
| Velocidad UART | 9600 baudios |
| Intervalo programado | 10 min |
| FPort | 2 |
| Longitud del payload | 11 bytes |
| Tipo de envío solicitado por el firmware disponible | Confirmado |
| Plataforma de recepción | The Things Network |

Las credenciales y claves privadas de acceso a la red no se incluyen en esta documentación.

Los registros UART disponibles de P5 contienen solicitudes de envío confirmado, pero no contienen consultas CFS registradas. No permiten establecer el resultado de confirmación ACK.

## 4. Estructura de los paquetes

| Bytes | Variable | Codificación |
|---|---|---|
| 1–2 | PM2.5 promedio | Entero de 16 bits sin signo, escala ×10 |
| 3–4 | Temperatura promedio | Entero de 16 bits con signo, escala ×10 |
| 5–6 | Humedad relativa promedio | Entero de 16 bits sin signo, escala ×10 |
| 7 | Minutos válidos | Entero de 8 bits sin signo |
| 8–11 | ID del paquete | Entero de 32 bits sin signo |
| **Total** | | **11 bytes** |

Los promedios ambientales se representan mediante valores enteros escalados por un factor de diez, en orden big endian.

En el firmware disponible el identificador corresponde al cierre de la ventana; los registros de P5 emplean el inicio de la ventana como etiqueta temporal.

La decodificación se realiza mediante [Decoder_TTN.js](../codigo/Decoder_TTN.js).

Sus restricciones de validación son compatibles con los registros actuales; la compatibilidad con todas las salidas posibles del firmware de inicio inmediato requiere verificación.

## 5. Registro de la comunicación

El firmware registra los eventos en LORA_TX.CSV y UART.CSV.

| Estado | Descripción |
|---|---|
| Solicitud | Petición de transmisión al LA66. |
| Aceptado | Comando aceptado por el módulo. |
| TX Done | Evento local de transmisión registrado. |
| ACK | Estado de confirmación, cuando puede determinarse. |
| RX | Mensaje recibido según los registros de TTN. |

La aceptación de un comando no implica necesariamente la recepción del paquete en TTN.

Un estado ACK no determinado no demuestra pérdida ni confirmación. La recepción se evalúa mediante la conciliación de los identificadores de TX y RX.

## 6. Indicadores de comunicación

### 6.1. PDR según registros

PDR_reg (%) = (N_RX_TX / N_TX) × 100

Donde:

- N_TX: número de paquetes con TX Done registrado.
- N_RX_TX: número de identificadores únicos recibidos que coinciden con dichos paquetes.

### 6.2. Recepción respecto a ventanas programadas

Rp (%) = (N_RX / Np) × 100

Donde:

- N_RX: número de identificadores únicos recibidos correspondientes a las ventanas programadas.
- Np: número total de ventanas programadas.

### 6.3. Parámetros de señal

- RSSI: intensidad de señal recibida, expresada en dBm.
- SNR: relación señal a ruido, expresada en dB.

Se calculan el promedio, mínimo, máximo y desviación estándar muestral de los registros disponibles.

## 7. Evaluación de P5

Fecha: 05/12/2026.

Periodo analizado: 06:00–21:00, hora local (15 h).

| Parámetro | Resultado |
|---|---:|
| Ventanas programadas | 90 |
| Solicitudes aceptadas | 90 |
| Solicitudes rechazadas | 0 |
| Paquetes con TX Done registrado | 90 |
| Estados ACK no determinados | 90 |
| Recepciones únicas conciliadas | 90 |
| PDR según registros (%) | 100 |
| Recepción respecto a ventanas programadas (%) | 100 |

| Variable | Promedio | Mínimo | Máximo | Desv. est. muestral |
|---|---:|---:|---:|---:|
| RSSI (dBm) | -56,93 | -66,00 | -48,00 | 5,54 |
| SNR (dB) | 9,99 | 7,50 | 12,50 | 1,62 |

Los promedios codificados coinciden en 268 de los 270 valores ambientales y en 88 de los 90 paquetes.

Se identificaron diferencias de 0,1 µg/m³ en PM2.5 (15:20) y de 0,1 puntos porcentuales en humedad relativa (17:40). Se conservan en CONCILIACION.csv sin modificar los datos de entrada. Su causa exacta no ha sido determinada.

Los cálculos se realizan mediante [Procesar_P5.py](../codigo/Procesar_P5.py).

Los registros, el Excel y los archivos procesados se encuentran en [P5_Comunicacion_LoRaWAN](../datos_ejemplo/P5_Comunicacion_LoRaWAN/).

## 8. Alcance de la evaluación

El evento TX Done es un estado local registrado y no una verificación independiente de las emisiones de radiofrecuencia.

Los indicadores corresponden a la conciliación de los archivos CSV disponibles.

Los identificadores de los registros de P5 corresponden al inicio de las ventanas; el firmware publicado genera el identificador al cierre.

La hora efectiva de transmisión, la procedencia de los eventos originales y la correspondencia exacta del firmware ejecutado requieren confirmación documental independiente.

Los estados ACK no determinados no se interpretan como confirmaciones ni como paquetes perdidos.
