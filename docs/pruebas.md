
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
| P4 | Fundo Santa Marta | 30/11/2026 | 24 h | Comparación gravimétrica. |
| P5 | Av. Ejército | 18/11/2026 | 9 h | Comunicación LoRaWAN. |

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

La comparación se realizó durante periodos de 24 horas en el Fundo Maldonado y el Fundo Santa Marta.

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

El periodo considerado corresponde al 18 de noviembre de 2026, entre las 07:30 y las 16:30 horas.

### 5.1. Registros disponibles

| Parámetro | Cantidad |
|---|---:|
| Registros por segundo | 32400 |
| Registros por minuto | 540 |
| Ventanas programadas | 54 |
| Solicitudes registradas | 54 |
| Solicitudes aceptadas | 51 |
| Solicitudes rechazadas | 3 |
| Paquetes con TX Done registrado | 51 |
| Recepciones únicas conciliadas | 51 |

### 5.2. Indicadores de comunicación

PDR según registros = (51 / 51) × 100 = 100 %

Recepción respecto a ventanas programadas = (51 / 54) × 100 = 94,44 %

### 5.3. Estadísticas de recepción

| Variable | Promedio | Mínimo | Máximo | Desv. est. |
|---|---:|---:|---:|---:|
| RSSI (dBm) | -55,82 | -65,40 | -48,40 | 4,82 |
| SNR (dB) | 9,90 | 7,50 | 12,20 | 1,36 |

### 5.4. Procesamiento

Los registros se analizaron mediante el programa [Procesar_P5.py](../codigo/Procesar_P5.py).

Se verificaron las marcas temporales, los promedios, la estructura del payload y la correspondencia entre los identificadores de transmisión y recepción.

Los resultados corresponden a la consistencia de los registros disponibles y no establecen una verificación independiente del PDR físico.

Los archivos se encuentran en [P5_Comunicacion_LoRaWAN](../datos_ejemplo/P5_Comunicacion_LoRaWAN/).

## 6. Documentación de las pruebas

| Recurso | Contenido |
|---|---|
| [datos_ejemplo](../datos_ejemplo/) | Registros y cálculos experimentales. |
| [imagenes](../imagenes/) | Documentación visual del sistema. |
| [videos](../videos/) | Material audiovisual de funcionamiento. |
| [diagramas](../diagramas/) | Arquitectura y diagramas técnicos. |
| [codigo](../codigo/) | Firmware, decoder y procesamiento de datos. |

## 7. Alcances

La evaluación comprende los periodos de monitoreo disponibles en los cinco puntos seleccionados.

La incertidumbre metrológica de las concentraciones gravimétricas y la procedencia de los registros originales de comunicación requieren confirmación documental.

La autonomía y el consumo energético del nodo completo no fueron determinados experimentalmente.

