# Datos del sistema de monitoreo de PM2.5

## 1. Descripción general

Esta carpeta contiene los archivos de datos utilizados para el análisis y evaluación del sistema de monitoreo de material particulado fino (PM2.5), desarrollado con el sensor Sensirion SEN66, Arduino Mega 2560 y comunicación LoRaWAN.

Los datos están organizados según las tres etapas de evaluación consideradas en el proyecto: funcionamiento y almacenamiento del nodo, comparación de las mediciones con un instrumento independiente y evaluación de la comunicación inalámbrica.

## 2. Organización de los datos

| Carpeta | Puntos de monitoreo | Descripción |
|---|---|---|
| [P1_P2_Funcionamiento/](P1_P2_Funcionamiento/) | P1 y P2 | Registros de PM2.5 utilizados para evaluar el funcionamiento del nodo y la continuidad de los datos disponibles. |
| [P3_P4_Comparacion/](P3_P4_Comparacion/) | P3 y P4 | Registros del SEN66, documentación gravimétrica y cálculo de los indicadores de comparación. |
| [P5_Comunicacion_LoRaWAN/](P5_Comunicacion_LoRaWAN/) | P5 | Registros locales, UART, RUN, recepción TTN y cálculo de disponibilidad y PDR según registros. |

## 3. Puntos de monitoreo

| Punto | Ubicación | Objetivo |
|---|---|---|
| P1 | Óvalo Mariscal Castilla, Arequipa | Evaluación del funcionamiento y almacenamiento del nodo. |
| P2 | Avenida Independencia, Arequipa | Evaluación del funcionamiento y almacenamiento del nodo. |
| P3 | Fundo Maldonado, Socabaya | Comparación del SEN66 con el método gravimétrico. |
| P4 | Fundo Santa Martha, Socabaya | Comparación del SEN66 con el método gravimétrico. |
| P5 | Avenida Ejército, Arequipa | Evaluación de la comunicación LoRaWAN y recepción de mensajes en TTN. |

## 4. Características de los registros

### P1 y P2: Funcionamiento del nodo

Se analizaron periodos de 8 horas, comprendidos entre las 08:00 y las 16:00 horas.

Los archivos procesados contienen 2880 registros por punto, con intervalos de 10 segundos.

Se calcularon estadísticas descriptivas de las concentraciones de PM2.5 y se revisó la continuidad temporal de los registros disponibles.

### P3 y P4: Comparación de mediciones

Se analizaron periodos de 24 horas en cada punto, correspondientes al 1 de diciembre de 2026 en P3 y al 30 de noviembre de 2026 en P4.

Para cada punto se consideraron 1440 registros del SEN66, obtenidos a intervalos de un minuto, y una concentración gravimétrica de 24 horas.

Los indicadores utilizados fueron:

- Disponibilidad de datos (D).
- MBE: sesgo medio.
- MAE: error absoluto medio.
- RMSE: raíz del error cuadrático medio.
- Error relativo absoluto.

Asimismo, se analizaron los valores de temperatura y humedad relativa para caracterizar las condiciones ambientales durante el monitoreo.

### P5: Comunicación LoRaWAN

Se consideraron los registros del 5 de diciembre de 2026, entre las 06:00 y las 21:00 horas, con 90 ventanas programadas de diez minutos.

Los seis archivos CSV contienen 54000 registros individuales (53999 válidos), 900 promedios por minuto, 90 registros de transmisión, 90 mensajes únicos de recepción, 450 registros UART y tres eventos RUN.

La disponibilidad de datos fue de 99,9981 %. El PDR según registros fue de 100 % (90/90), al igual que la recepción respecto a las ventanas programadas. Los 90 estados ACK se mantienen como no determinados.

Los [registros y cálculos de P5](P5_Comunicacion_LoRaWAN/) se conservan separados de las [versiones históricas](P5_Comunicacion_LoRaWAN/historico/).

## 5. Procesamiento de los datos

Los archivos se utilizaron para:

- Analizar las concentraciones promedio, mínimas, máximas y desviaciones estándar de PM2.5.
- Revisar la continuidad de los registros de monitoreo.
- Comparar las concentraciones promedio de 24 horas del SEN66 con las obtenidas mediante el método gravimétrico.
- Calcular los indicadores MBE, MAE y RMSE.
- Validar los promedios de P5, decodificar los paquetes y conciliar los registros TX, RX, UART y RUN.
- Calcular los indicadores de disponibilidad, PDR y estadísticas de RSSI y SNR.

Los archivos de entrada y los resultados procesados se mantienen diferenciados.

En P5, [Procesar_P5.py](../codigo/Procesar_P5.py) genera los ocho CSV de resultados sin modificar los datos de entrada.

El [Excel de cálculos](P5_Comunicacion_LoRaWAN/Calculos_PDR_P5.xlsx) complementa el procesamiento. Los hashes SHA-256 permiten identificar los archivos analizados, sin acreditar por sí solos su procedencia experimental.

## 6. Documentación complementaria

- **[Código fuente](../codigo/):** firmware de 15 horas, decodificador TTN y procesamiento Python.
- **[Diagramas](../diagramas/):** esquemas de arquitectura, conexiones y flujo de funcionamiento.
- **[Documentación técnica](../docs/):** componentes, formato de datos, funcionamiento y configuración del sistema.
- **[Evidencias](../evidencias/):** registros fotográficos de alimentación y distribución interna.

| Documento | Contenido |
|---|---|
| [componentes.md](../docs/componentes.md) | Descripción de los componentes utilizados. |
| [conexiones.md](../docs/conexiones.md) | Conexiones entre el Arduino Mega 2560 y los módulos del sistema. |
| [formato-datos.md](../docs/formato-datos.md) | Estructura y descripción de los archivos de datos. |
| [funcionamiento.md](../docs/funcionamiento.md) | Secuencia de adquisición, procesamiento, almacenamiento y transmisión. |

## 7. Proyecto de investigación

Los archivos forman parte del artículo:

**Desarrollo y evaluación de un sistema de bajo costo para el monitoreo de PM2.5 basado en el sensor SEN66 con comunicación LoRaWAN.**

Escuela Profesional de Ingeniería Electrónica  
Universidad Nacional de San Agustín de Arequipa  
Arequipa, Perú.
