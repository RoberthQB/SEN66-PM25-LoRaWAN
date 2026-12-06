# Datos del sistema de monitoreo de PM2.5

## 1. Descripción general

Esta carpeta contiene los archivos de datos utilizados para el análisis y evaluación del sistema de monitoreo de material particulado fino (PM2.5), desarrollado con el sensor Sensirion SEN66, Arduino Mega 2560 y comunicación LoRaWAN.

Los datos están organizados según las tres etapas de evaluación consideradas en el proyecto: funcionamiento y almacenamiento del nodo, comparación de las mediciones con un instrumento independiente y evaluación de la comunicación inalámbrica.

## 2. Organización de los datos

| Carpeta | Puntos de monitoreo | Descripción |
|---|---|---|
| `P1_P2_Funcionamiento/` | P1 y P2 | Registros de PM2.5 utilizados para evaluar el funcionamiento del nodo y la continuidad de los datos disponibles. |
| `P3_P4_Comparacion/` | P3 y P4 | Registros del SEN66, documentación gravimétrica y cálculo de los indicadores de comparación. |
| `P5_Comunicacion_LoRaWAN/` | P5 | Registros disponibles de TTN y cálculo preliminar de la tasa de entrega de paquetes (PDR). |

## 3. Puntos de monitoreo

| Punto | Ubicación | Objetivo |
|---|---|---|
| P1 | Óvalo Mariscal Castilla, Arequipa | Evaluación del funcionamiento y almacenamiento del nodo. |
| P2 | Avenida Independencia, Arequipa | Evaluación del funcionamiento y almacenamiento del nodo. |
| P3 | Fundo Maldonado, Socabaya | Comparación del SEN66 con el método gravimétrico. |
| P4 | Fundo Santa Marta, Socabaya | Comparación del SEN66 con el método gravimétrico. |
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

Se consideró el periodo comprendido entre las 07:30 y las 16:30 horas, con una transmisión programada cada 10 minutos.

El archivo disponible contiene 54 mensajes registrados en TTN, entre las 07:40 y las 16:30 horas.

Para el cálculo preliminar del PDR se consideraron 55 transmisiones y 54 mensajes recibidos, obteniéndose un valor de 98,18 %. Este resultado depende de confirmar la transmisión inicial considerada en el cálculo y de verificar la procedencia de los mensajes registrados.

## 5. Procesamiento de los datos

Los archivos se utilizaron para:

- Analizar las concentraciones promedio, mínimas, máximas y desviaciones estándar de PM2.5.
- Revisar la continuidad de los registros de monitoreo.
- Comparar las concentraciones promedio de 24 horas del SEN66 con las obtenidas mediante el método gravimétrico.
- Calcular los indicadores MBE, MAE y RMSE.
- Analizar los intervalos de recepción de los mensajes LoRaWAN.
- Documentar el procedimiento de cálculo del PDR.

Los archivos originales y los resultados procesados deben mantenerse diferenciados para facilitar la revisión de los cálculos.

## 6. Documentación complementaria

La documentación del sistema de monitoreo de PM2.5 se encuentra organizada en las siguientes carpetas del repositorio:

- **[Código fuente](../codigo/):** contiene el programa `Monitoreo_SEN66_LA66_PDR.ino`, desarrollado para la adquisición, el procesamiento, el almacenamiento y la transmisión de las mediciones mediante LoRaWAN.
- **[Diagramas](../diagramas/):** contiene los esquemas de arquitectura, conexiones eléctricas y flujo de funcionamiento del sistema.
- **[Documentación técnica](../docs/):** incluye información sobre los componentes, conexiones, formato de datos, funcionamiento y configuración del sistema.

Los principales documentos técnicos disponibles son:

| Documento | Contenido |
|---|---|
| [componentes.md](../docs/componentes.md) | Descripción de los componentes utilizados. |
| [conexiones.md](../docs/conexiones.md) | Conexiones entre el Arduino Mega 2560 y los módulos del sistema. |
| [formato-datos.md](../docs/formato-datos.md) | Estructura y descripción de los archivos de datos. |
| [funcionamiento.md](../docs/funcionamiento.md) | Secuencia de adquisición, procesamiento, almacenamiento y transmisión. |

La información complementaria permite consultar la implementación del nodo SEN66 y el procedimiento empleado para registrar y procesar las mediciones.

## 7. Proyecto de investigación

Los archivos forman parte del artículo:

**Desarrollo y evaluación de un sistema de bajo costo para la medición de PM2.5 basado en el sensor SEN66.**

Escuela Profesional de Ingeniería Electrónica  
Universidad Nacional de San Agustín de Arequipa  
Arequipa, Perú.
