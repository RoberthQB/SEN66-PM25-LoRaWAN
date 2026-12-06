
# Evaluación del funcionamiento y almacenamiento del SEN66

Esta carpeta contiene los registros de monitoreo obtenidos durante las pruebas de funcionamiento del sistema de medición de PM2.5 basado en el sensor SEN66 y Arduino Mega 2560.

Las pruebas se realizaron en dos puntos de la ciudad de Arequipa, con el propósito de evaluar la adquisición y el almacenamiento local de las mediciones.

## 1. Puntos de monitoreo

| Punto | Ubicación | Fecha | Horario | Duración |
|---|---|---|---|---|
| P1 | Óvalo Mariscal Castilla | 16/11/2026 | 08:00–16:00 | 8 h |
| P2 | Avenida Independencia | 17/11/2026 | 08:00–16:00 | 8 h |

## 2. Archivos disponibles

- [P1 – Óvalo Mariscal Castilla](P1_Ovalo_Mariscal_Castilla.csv)
- [P2 – Avenida Independencia](P2_Avenida_Independencia.csv)

Cada archivo procesado contiene 2880 registros, correspondientes a un periodo de ocho horas con intervalos de diez segundos.

## 3. Variables registradas

| Variable | Unidad | Descripción |
|---|---|---|
| PM2.5 | µg/m³ | Concentración de material particulado fino |
| Temperatura | °C | Temperatura ambiental |
| Humedad relativa | % | Humedad relativa del aire |
| Fecha | — | Fecha de medición |
| Hora | — | Hora de registro |

## 4. Procesamiento de datos

Se calcularon los siguientes indicadores estadísticos para las concentraciones de PM2.5:

- Concentración promedio.
- Concentración mínima.
- Concentración máxima.
- Desviación estándar.
- Completitud de los registros procesados.

La continuidad del almacenamiento se evaluó mediante la revisión de las marcas temporales, identificando posibles interrupciones o registros faltantes.

Los resultados de estas pruebas corresponden a la evaluación del funcionamiento y almacenamiento del nodo SEN66.

## 5. Verificación de los registros

| Parámetro | P1 | P2 |
|---|---:|---:|
| Duración (h) | 8 | 8 |
| Intervalo de los registros (s) | 10 | 10 |
| Registros esperados | 2880 | 2880 |
| Registros disponibles | 2880 | 2880 |
| Registros duplicados | 0 | 0 |
| Registros faltantes | 0 | 0 |
| Completitud (%) | 100 | 100 |

Los archivos contienen marcas temporales desde
las 08:00:00 hasta las 15:59:50 horas.

La completitud corresponde a los registros procesados
de diez segundos y no a la totalidad de las lecturas
individuales programadas cada segundo.
