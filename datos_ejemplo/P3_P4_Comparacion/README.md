
# Comparación de las mediciones de PM2.5 – SEN66 y TISCH

Esta carpeta contiene los registros de monitoreo utilizados para comparar las concentraciones de material particulado fino (PM2.5) obtenidas mediante el sensor SEN66 y los valores disponibles en los archivos TISCH.

Las pruebas se realizaron en dos puntos ubicados en el distrito de Socabaya, Arequipa.

## 1. Puntos de monitoreo

| Punto | Ubicación | Fecha | Horario | Duración |
|---|---|---|---|---|
| P3 | Fundo Maldonado - Socabaya | 01/12/2026 | 06:00–20:00 | 14 h |
| P4 | Fundo Santa Martha - Socabaya | 30/11/2026 | 06:00–20:00 | 14 h |

## 2. Archivos disponibles

### P3 – Fundo Maldonado

- [Registros del SEN66](P3_SEN66_Maldonado_PM25_Temp_Humedad%281%29.csv)
- [Registros TISCH](TISCH_MALDONADO_2026-12-01%281%29.csv)

### P4 – Fundo Santa Martha

- [Registros del SEN66](P4_SEN66_Santa_Martha_PM25_Temperatura_Humedad%281%29.csv)
- [Registros TISCH](TISCH_SANTA_MARTHA_2026-11-30%281%29.csv)

## 3. Variables registradas

| Variable | Unidad | Descripción |
|---|---|---|
| PM2.5 | µg/m³ | Concentración de material particulado fino |
| Temperatura | °C | Temperatura ambiental |
| Humedad relativa | % | Humedad relativa del aire |
| Fecha | — | Fecha de medición |
| Hora | — | Hora de registro |

Los archivos TISCH conservan las demás variables incluidas en los registros proporcionados.

## 4. Procesamiento de datos

Para cada punto se consideró un periodo de 14 horas, comprendido entre las 06:00 y las 20:00 horas.

Los registros del SEN66, disponibles a intervalos de un minuto, se agruparon en promedios de diez minutos para establecer intervalos equivalentes con los registros TISCH.

Las diferencias entre ambos conjuntos de datos se analizaron mediante los siguientes indicadores:

- **MBE:** error medio de sesgo.
- **MAE:** error absoluto medio.
- **RMSE:** raíz del error cuadrático medio.

Los indicadores permiten describir las diferencias entre las concentraciones de PM2.5 registradas en ambos conjuntos de datos. La validación gravimétrica requiere verificar de manera independiente los resultados del pesaje de filtros y el volumen de aire muestreado.

