# Formato y estructura de los datos

## 1. Descripción

El sistema utiliza archivos CSV para almacenar las mediciones del SEN66 y los eventos asociados a la comunicación LoRaWAN. Se distingue la estructura del firmware disponible de los registros entregados para el análisis de P5.

## 2. Archivos generados por el firmware disponible

### 2.1. PM25SEG.CSV

| Campo | Descripción |
|---|---|
| Fecha | Fecha del registro. |
| Hora | Hora del registro. |
| PM2.5_ug_m3 | Concentración de PM2.5 en µg/m³. |
| Temperatura_C | Temperatura en °C. |
| Humedad_pct | Humedad relativa en %. |
| Valida | 1 para lectura válida y 0 para lectura inválida. |

El firmware almacena NA para las variables de lecturas inválidas. No garantiza una fila por cada segundo transcurrido; la completitud se verifica posteriormente mediante las marcas temporales.

En el CSV disponible de P5, el primer registro presenta valores numéricos y Valida=0. Se excluye de los promedios.

### 2.2. PM25MIN.CSV

| Campo | Descripción |
|---|---|
| Fecha | Fecha del registro. |
| Minuto | Etiqueta temporal del minuto. |
| PM2.5_prom_ug_m3 | Concentración promedio de PM2.5. |
| Temperatura_prom_C | Temperatura promedio. |
| Humedad_prom_pct | Humedad relativa promedio. |
| N_validas | Número de muestras válidas. |

### 2.3. LORA_TX.CSV

| Campo | Descripción |
|---|---|
| Fecha | Fecha asociada al identificador del paquete. |
| Hora | Hora asociada al identificador del paquete. |
| ID_Paquete | Identificador temporal. |
| N_Muestras_Validas | Número de muestras válidas acumuladas. |
| PM25_Promedio | PM2.5 promedio registrado en µg/m³. |
| Aceptado | Estado de aceptación del comando. |
| TX_Done | Estado local de transmisión. |
| ACK | Estado de confirmación registrado. |
| Estado_TX | Clasificación final de transmisión. |
| Detalle | Información complementaria. |

Los campos de estado pueden contener 1, 0 o NA, según corresponda. NA indica que el estado no ha sido determinado. La aceptación del comando, TX Done y ACK se analizan por separado.

### 2.4. UART.CSV

| Campo | Descripción |
|---|---|
| Fecha | Fecha del evento. |
| Hora | Hora del evento. |
| Millis | Tiempo registrado mediante millis(), en milisegundos. |
| ID_Paquete | Identificador asociado. |
| Direccion | Dirección o tipo de registro UART. |
| Linea | Contenido de la comunicación. |

### 2.5. RUN.CSV

| Campo | Descripción |
|---|---|
| Fecha | Fecha del evento. |
| Hora | Hora del evento. |
| Inicio_RTC | Etiqueta RTC del inicio. |
| Fin_RTC | Etiqueta RTC del final previsto. |
| Evento | Tipo de evento. |
| Detalle | Información complementaria. |

## 3. Estructura del payload LoRaWAN

Los paquetes contienen 11 bytes y utilizan el puerto LoRaWAN 2.

| Bytes | Variable | Codificación |
|---|---|---|
| 1–2 | PM2.5 promedio | Entero de 16 bits sin signo, escala ×10 |
| 3–4 | Temperatura promedio | Entero de 16 bits con signo, escala ×10 |
| 5–6 | Humedad relativa promedio | Entero de 16 bits sin signo, escala ×10 |
| 7 | Minutos válidos | Entero de 8 bits sin signo |
| 8–11 | ID del paquete | Entero de 32 bits sin signo |
| **Total** | | **11 bytes** |

Los campos de varios bytes utilizan el orden big endian.

En el firmware publicado, el identificador se obtiene del RTC al cierre de la ventana. En los CSV de P5, los identificadores corresponden al inicio de las ventanas.

Estos identificadores representan etiquetas del reloj configurado en hora local y no deben interpretarse directamente como marcas UTC.

## 4. Decodificación en TTN

El programa [Decoder_TTN.js](../codigo/Decoder_TTN.js) verifica la longitud, FPort, número de minutos válidos y rangos de codificación.

| Campo | Unidad |
|---|---|
| pm25_promedio | µg/m³ |
| temperatura_promedio | °C |
| humedad_promedio | % |
| minutos_validos | min |
| id_paquete | — |

El decodificador disponible exige identificadores múltiplos de 600 segundos, de 1 a 10 minutos válidos y PM2.5 codificado hasta 60000.

Los registros actuales cumplen estas restricciones. El firmware de inicio inmediato puede producir identificadores no alineados y otros valores fuera de dichos límites, por lo que la compatibilidad general requiere verificación antes de nuevas evaluaciones.

## 5. Archivos utilizados en P5

Los seis CSV correspondientes al 05/12/2026 se encuentran en [P5_Comunicacion_LoRaWAN](../datos_ejemplo/P5_Comunicacion_LoRaWAN/).

### PM25SEG_2026-12-05_AV_EJERCITO.csv

```text
Fecha,Hora,PM2.5_ug_m3,Temperatura_C,Humedad_pct,Valida
```

### PM25MIN_2026-12-05_AV_EJERCITO.csv

```text
Fecha,Minuto,PM2.5_prom_ug_m3,Temperatura_prom_C,Humedad_prom_pct,N_validas
```

### LORA_TX_2026-12-05_AV_EJERCITO.csv

```text
Fecha,Hora,ID_Paquete,N_Muestras_Validas,PM25_Promedio,Aceptado,TX_Done,ACK,Estado_TX,Detalle
```

### TTN_UPLINKS_AV_EJERCITO_2026-12-05.csv

```text
Fecha,Hora,Device_ID,f_cnt,f_port,frm_payload_base64,payload_hex_verificacion,gateway_id,rssi_dbm,snr_db,frecuencia_mhz,data_rate,resultado
```

### UART_2026-12-05_AV_EJERCITO.csv

```text
Fecha,Hora,Millis,ID_Paquete,Direccion,Linea
```

### RUN_2026-12-05_AV_EJERCITO.csv

```text
Fecha,Hora,Inicio_RTC,Fin_RTC,Evento,Detalle;;;;
```

El encabezado RUN contiene separadores de punto y coma adicionales. El procesamiento conserva el contenido y reconoce los seis campos lógicos.

En UART, 90 filas presentan el registro completo entre comillas y se reinterpretan al leer el CSV. Los archivos de entrada se conservan sin cambios.

## 6. Variables de comunicación

| Variable | Descripción |
|---|---|
| ID_Paquete | Identificador utilizado para conciliar TX y RX. |
| Device_ID | Identificador del dispositivo. |
| f_cnt | Contador de tramas ascendentes. |
| f_port | Puerto de aplicación LoRaWAN. |
| frm_payload_base64 | Carga útil codificada en Base64. |
| payload_hex_verificacion | Representación hexadecimal del paquete. |
| gateway_id | Identificador de la puerta de enlace. |
| rssi_dbm | Indicador de intensidad de señal recibida en dBm. |
| snr_db | Relación señal a ruido en dB. |
| frecuencia_mhz | Frecuencia registrada en MHz. |
| data_rate | Configuración de velocidad de datos. |
| resultado | Texto registrado en el CSV; no constituye por sí solo confirmación ACK. |

## 7. Procesamiento de los registros

El programa [Procesar_P5.py](../codigo/Procesar_P5.py) genera los siguientes archivos:

| Archivo | Descripción |
|---|---|
| VALIDACION.csv | Validación de los promedios por minuto. |
| CONCILIACION.csv | Conciliación de las ventanas de transmisión y recepción. |
| PDR.csv | Indicadores de disponibilidad y comunicación. |
| ESTADISTICAS.csv | Estadísticas descriptivas de los registros. |
| TTN_DECODIFICADO.csv | Decodificación de los paquetes LoRaWAN. |
| UART_VALIDACION.csv | Validación de los registros UART. |
| RUN_VALIDACION.csv | Validación de los eventos de ejecución. |
| FUENTES.csv | Identificación SHA-256 de los seis archivos de entrada. |

Los resultados se encuentran en [resultados_P5](../datos_ejemplo/P5_Comunicacion_LoRaWAN/resultados_P5/).

El [Excel de cálculos](../datos_ejemplo/P5_Comunicacion_LoRaWAN/Calculos_PDR_P5.xlsx) complementa el análisis.

## 8. Trazabilidad

Los promedios codificados coinciden en 268 de los 270 valores ambientales y en 88 de los 90 paquetes.

Se identificaron diferencias de 0,1 µg/m³ en PM2.5 (15:20) y de 0,1 puntos porcentuales en humedad relativa (17:40). Se conservan en CONCILIACION.csv sin modificar los datos de entrada. Su causa exacta no ha sido determinada.

Los indicadores corresponden a la conciliación de los archivos CSV disponibles. Los identificadores de los registros de P5 corresponden al inicio de las ventanas; el firmware publicado genera el identificador al cierre.

La hora efectiva de transmisión, la procedencia de los eventos originales y la correspondencia exacta del firmware ejecutado requieren confirmación documental independiente.

Los estados ACK no determinados no se interpretan como confirmaciones ni como paquetes perdidos.
