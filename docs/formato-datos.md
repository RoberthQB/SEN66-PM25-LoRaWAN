
# Formato y estructura de los datos

## 1. Descripción

El sistema utiliza archivos CSV para almacenar las mediciones del SEN66 y los eventos asociados a la comunicación LoRaWAN.

La estructura de los archivos depende de la versión del firmware y del procedimiento de procesamiento utilizado.

## 2. Archivos generados por el firmware disponible

### 2.1. PM25SEG.CSV

Contiene los registros individuales correspondientes a los segundos programados.

| Campo | Descripción |
|---|---|
| Fecha | Fecha del registro. |
| Hora | Hora del registro. |
| PM2.5_ug_m3 | Concentración de PM2.5 en µg/m³. |
| Temperatura_C | Temperatura en °C. |
| Humedad_pct | Humedad relativa en %. |
| Valida | Indicador de validez de la medición. |
| Estado | Estado de la lectura. |

El indicador Valida toma el valor 1 cuando la lectura es válida y 0 cuando es inválida u omitida.

Los valores no disponibles se representan mediante NA.

### 2.2. PM25MIN.CSV

Contiene los promedios de las mediciones válidas correspondientes a cada minuto.

| Campo | Descripción |
|---|---|
| Fecha | Fecha del registro. |
| Minuto | Hora de inicio del minuto. |
| PM2.5_prom_ug_m3 | Concentración promedio de PM2.5. |
| Temperatura_prom_C | Temperatura promedio. |
| Humedad_prom_pct | Humedad relativa promedio. |
| N_validas | Número de muestras válidas. |

### 2.3. LORA_TX.CSV

Contiene los eventos relacionados con la preparación, solicitud y transmisión de los paquetes.

| Campo | Descripción |
|---|---|
| Fecha_evento | Fecha del evento. |
| Hora_evento | Hora del evento. |
| ID_Paquete | Identificador de la ventana. |
| N_Muestras_Validas | Número total de muestras válidas. |
| N_Minutos_Validos | Número de minutos con muestras válidas. |
| Payload_HEX | Carga útil en formato hexadecimal. |
| Aceptado | Estado de aceptación de la solicitud. |
| TX_Done | Estado de transmisión registrado. |
| ACK | Estado de confirmación registrado, cuando corresponde. |
| Evento | Tipo de evento. |
| Detalle | Información complementaria. |
| PM2.5_prom_ug_m3 | PM2.5 promedio. |
| Temperatura_prom_C | Temperatura promedio. |
| Humedad_prom_pct | Humedad relativa promedio. |

Los estados no determinados se representan mediante NA.

Un mismo identificador puede presentar varios eventos dentro del archivo.

### 2.4. UART.CSV

Contiene los comandos enviados y las respuestas recibidas mediante la interfaz UART del módulo LA66.

| Campo | Descripción |
|---|---|
| Fecha | Fecha del evento. |
| Hora | Hora del evento. |
| Millis | Tiempo transcurrido desde el inicio del programa. |
| ID_Paquete | Identificador del paquete asociado. |
| Direccion | Dirección o tipo de registro UART. |
| Linea | Contenido de la comunicación. |

### 2.5. RUN.CSV

Contiene los eventos generales de ejecución del programa.

| Campo | Descripción |
|---|---|
| Fecha | Fecha del evento. |
| Hora | Hora del evento. |
| Inicio_RTC | Inicio programado. |
| Fin_RTC | Finalización programada. |
| Evento | Tipo de evento. |
| Detalle | Información complementaria. |

## 3. Estructura del payload LoRaWAN

Los paquetes contienen 11 bytes y utilizan el puerto LoRaWAN 2.

| Bytes | Variable | Codificación |
|---|---|---|
| 1–2 | PM2.5 | Entero de 16 bits sin signo. Valor × 10. |
| 3–4 | Temperatura | Entero de 16 bits con signo. Valor × 10. |
| 5–6 | Humedad relativa | Entero de 16 bits sin signo. Valor × 10. |
| 7 | Minutos válidos | Entero de 8 bits, de 1 a 10. |
| 8–11 | ID del paquete | Entero de 32 bits sin signo. |

Los campos de varios bytes utilizan el orden big endian.

El identificador representa el cierre de la ventana según el reloj RTC configurado en hora local.

Este identificador no debe interpretarse directamente como una marca temporal UTC.

## 4. Decodificación en TTN

El programa [Decoder_TTN.js](../codigo/Decoder_TTN.js) verifica la longitud del paquete, el puerto LoRaWAN, el número de minutos válidos y los rangos de codificación.

Los campos obtenidos son:

| Campo | Unidad |
|---|---|
| pm25_promedio | µg/m³ |
| temperatura_promedio | °C |
| humedad_promedio | % |
| minutos_validos | min |
| id_paquete | — |

## 5. Archivos utilizados en P5

Los archivos CSV disponibles para el análisis de P5 presentan la siguiente estructura.

### PM25SEG_AV_EJERCITO_18-11-2026.csv

Fecha, Hora, PM2.5, Temperatura, Humedad.

### PM25MIN_AV_EJERCITO_18-11-2026.csv

Fecha, Hora, PM2.5, Temperatura, Humedad.

### LORA_TX_AV_EJERCITO_18-11-2026.csv

Fecha, Hora, ID paquete, PM2.5 promedio, FPort, Bytes, Aceptado, TX Done, ACK, Estado.

### TTN_UPLINKS_AV_EJERCITO_18-11-2026.csv

Fecha, Hora, Device_ID, f_cnt, f_port, frm_payload_base64, payload_hex_verificacion, gateway_id, rssi_dbm, snr_db, frecuencia_mhz, data_rate, resultado.

## 6. Variables de comunicación

| Variable | Descripción |
|---|---|
| ID paquete | Identificador utilizado para conciliar TX y RX. |
| f_cnt | Contador de tramas ascendentes. |
| f_port | Puerto de aplicación LoRaWAN. |
| frm_payload_base64 | Carga útil codificada en Base64. |
| payload_hex_verificacion | Representación hexadecimal del paquete. |
| gateway_id | Identificador de la puerta de enlace. |
| rssi_dbm | Indicador de intensidad de señal recibida. |
| snr_db | Relación señal a ruido. |
| frecuencia_mhz | Frecuencia registrada en MHz. |
| data_rate | Configuración de velocidad de datos. |

## 7. Procesamiento de los registros

El programa [Procesar_P5.py](../codigo/Procesar_P5.py) genera los siguientes archivos:

| Archivo | Descripción |
|---|---|
| VALIDACION.csv | Verificación de promedios por minuto. |
| CONCILIACION.csv | Comparación de registros TX y RX por ventana. |
| PDR.csv | Indicadores de comunicación según los CSV. |
| ESTADISTICAS.csv | Estadísticas descriptivas. |
| TTN_DECODIFICADO.csv | Variables obtenidas del payload. |
| FUENTES.csv | Identificación y hash SHA-256 de los archivos utilizados. |

Los resultados se encuentran en [resultados_P5](../datos_ejemplo/P5_Comunicacion_LoRaWAN/resultados_P5/).

## 8. Trazabilidad

Los archivos utilizados en el análisis de P5 no tienen la misma estructura que los archivos generados por el firmware reconstruido.

Los registros de P5 no incluyen los campos individuales de validez de las mediciones ni los archivos UART.CSV y RUN.CSV.

El procesamiento permite comprobar la consistencia de los registros disponibles, sin establecer por sí mismo su procedencia experimental.

