# Pruebas y evaluación del sistema de monitoreo de PM2.5

## 1. Descripción

La evaluación del sistema se organizó en cinco puntos de monitoreo ubicados en Arequipa, distribuidos en tres etapas:

- Funcionamiento y almacenamiento del nodo.
- Comparación con el método gravimétrico.
- Evaluación de la comunicación LoRaWAN.

## 2. Puntos de monitoreo

| Punto | Ubicación | Fecha | Duración | Evaluación |
|---|---|---|---|---|
| P1 | Óvalo Mariscal Castilla | 16/11/2026 | 8 h | Funcionamiento y almacenamiento. |
| P2 | Av. Independencia | 17/11/2026 | 8 h | Funcionamiento y almacenamiento. |
| P3 | Fundo Maldonado | 01/12/2026 | 24 h | Comparación gravimétrica. |
| P4 | Fundo Santa Martha | 30/11/2026 | 24 h | Comparación gravimétrica. |
| P5 | Av. Ejército | 05/12/2026 | 15 h | Comunicación LoRaWAN. |

## 3. Funcionamiento y almacenamiento: P1 y P2

Se analizaron periodos de ocho horas, comprendidos entre las 08:00 y las 16:00 horas.

Cada archivo procesado contiene 2880 registros, correspondientes a intervalos de diez segundos.

### 3.1. Resultados estadísticos

| Punto | Promedio (µg/m³) | Mínimo (µg/m³) | Máximo (µg/m³) | Desv. est. (µg/m³) |
|---|---:|---:|---:|---:|
| P1 | 37,90 | 20,8 | 53,2 | 5,83 |
| P2 | 40,02 | 19,9 | 56,3 | 5,37 |

### 3.2. Disponibilidad de registros

| Parámetro | P1 | P2 |
|---|---:|---:|
| Registros esperados | 2880 | 2880 |
| Registros disponibles | 2880 | 2880 |
| Registros faltantes | 0 | 0 |
| Registros duplicados | 0 | 0 |
| Disponibilidad (%) | 100 | 100 |

La disponibilidad corresponde a los registros procesados de diez segundos.

Los registros individuales originales de un segundo requieren verificación.

Los archivos se encuentran en [P1_P2_Funcionamiento](../datos_ejemplo/P1_P2_Funcionamiento/).

## 4. Comparación de mediciones: P3 y P4

La comparación se realizó durante periodos de 24 horas en el Fundo Maldonado y el Fundo Santa Martha.

El nodo SEN66 se instaló sobre la superficie exterior del gabinete del instrumento gravimétrico, a una altura aproximada de 1,2 m respecto al suelo.

La separación entre las entradas de aire de ambos instrumentos se estimó entre 0,6 y 0,7 m.

Durante las pruebas se utilizó alimentación mediante una computadora portátil durante parte de la jornada y mediante el sistema de baterías del nodo durante las horas restantes.

### 4.1. Resultados de la comparación

| Parámetro | P3 | P4 |
|---|---:|---:|
| Registros por minuto | 1440 | 1440 |
| SEN66 (µg/m³) | 30,38 | 28,09 |
| Gravimétrico (µg/m³) | 33,36 | 30,94 |
| Diferencia (µg/m³) | -2,98 | -2,85 |
| Error relativo (%) | 8,94 | 9,20 |
| Disponibilidad (%) | 100 | 100 |

### 4.2. Indicadores de comparación

| Indicador | Resultado |
|---|---:|
| MBE (µg/m³) | -2,91 |
| MAE (µg/m³) | 2,91 |
| RMSE (µg/m³) | 2,92 |

Los indicadores se calcularon considerando los dos pares de concentraciones promedio de 24 horas.

Los resultados permiten cuantificar las diferencias entre ambos métodos, sin establecer una calibración del SEN66.

Los documentos de respaldo y archivos de cálculo se encuentran en [P3_P4_Comparacion](../datos_ejemplo/P3_P4_Comparacion/).

## 5. Comunicación LoRaWAN: P5

Se analizaron los registros del 5 de diciembre de 2026, entre las 06:00 y las 21:00 horas (UTC-5), durante 15 horas.

### 5.1. Registros disponibles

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

### 5.2. Indicadores de disponibilidad y comunicación

D (%) = (N_validos / N_esperados) × 100

D = (53999 / 54000) × 100 = 99,9981 %

PDR_reg (%) = (N_RX_TX / N_TX) × 100

PDR_reg = (90 / 90) × 100 = 100 %

Rp (%) = (N_RX / Np) × 100

Rp = (90 / 90) × 100 = 100 %

Donde:

- N_TX: número de paquetes con TX Done registrado.
- N_RX_TX: identificadores únicos recibidos conciliados con dichos paquetes.
- N_RX: identificadores únicos recibidos correspondientes a las ventanas programadas.
- Np: número de ventanas programadas.

### 5.3. Estadísticas de recepción

| Variable | Promedio | Mínimo | Máximo | Desv. est. muestral |
|---|---:|---:|---:|---:|
| RSSI (dBm) | -56,93 | -66,00 | -48,00 | 5,54 |
| SNR (dB) | 9,99 | 7,50 | 12,50 | 1,62 |

### 5.4. Procesamiento

Los registros se analizaron mediante [Procesar_P5.py](../codigo/Procesar_P5.py).

Se verificaron las marcas temporales, los promedios, la estructura del payload, la correspondencia de los identificadores TX y RX, los payloads y contadores UART y TTN, y los eventos RUN.

Los promedios codificados coinciden en 268 de los 270 valores ambientales y en 88 de los 90 paquetes.

Se identificaron diferencias de 0,1 µg/m³ en PM2.5 (15:20) y de 0,1 puntos porcentuales en humedad relativa (17:40). Se conservan en CONCILIACION.csv sin modificar los datos de entrada. Su causa exacta no ha sido determinada.

Los indicadores corresponden a la conciliación de los archivos CSV disponibles.

Los identificadores de los registros de P5 corresponden al inicio de las ventanas; el firmware publicado genera el identificador al cierre.

La hora efectiva de transmisión, la procedencia de los eventos originales y la correspondencia exacta del firmware ejecutado requieren confirmación documental independiente.

Los estados ACK no determinados no se interpretan como confirmaciones ni como paquetes perdidos.

Los archivos se encuentran en [P5_Comunicacion_LoRaWAN](../datos_ejemplo/P5_Comunicacion_LoRaWAN/).

Los cálculos se documentan en [Calculos_PDR_P5.xlsx](../datos_ejemplo/P5_Comunicacion_LoRaWAN/Calculos_PDR_P5.xlsx) y [resultados_P5](../datos_ejemplo/P5_Comunicacion_LoRaWAN/resultados_P5/).

## 6. Documentación de las pruebas

| Recurso | Contenido |
|---|---|
| [datos_ejemplo](../datos_ejemplo/) | Registros y cálculos experimentales. |
| [imagenes](../imagenes/) | Documentación visual del sistema. |
| [evidencias](../evidencias/) | Registros fotográficos de alimentación y distribución interna. |
| [videos](../videos/) | Material audiovisual de funcionamiento. |
| [diagramas](../diagramas/) | Arquitectura y diagramas técnicos. |
| [codigo](../codigo/) | Firmware, decoder y procesamiento de datos. |

## 7. Alcances

La evaluación comprende los periodos de monitoreo disponibles en los cinco puntos seleccionados.

La incertidumbre metrológica de las concentraciones gravimétricas y la procedencia de los registros originales de comunicación requieren confirmación documental.

La autonomía y el consumo energético del nodo completo no fueron determinados experimentalmente.
