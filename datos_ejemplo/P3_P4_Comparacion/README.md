# Comparación de las mediciones de PM2.5 – SEN66 y método gravimétrico

Esta carpeta contiene los registros utilizados para comparar las concentraciones de material particulado fino (PM2.5) obtenidas mediante el sensor SEN66 y el método gravimétrico.

Las pruebas se realizaron en dos puntos ubicados en el distrito de Socabaya, Arequipa.

## 1. Puntos de monitoreo

| Punto | Ubicación | Fecha | Duración |
|---|---|---|---|
| P3 | Fundo Maldonado | 01/12/2026 | 24 h |
| P4 | Fundo Santa Martha | 30/11/2026 | 24 h |

## 2. Archivos disponibles

- [Registros SEN66 – P3 Maldonado](SEN66_FUNDO_MALDONADO_2026-12-01_24H_PM25_T_HR.csv)
- [Registros SEN66 – P4 Santa Martha](SEN66_FUNDO_SANTA_MARTA_2026-11-30_24H_PM25_T_HR.csv)
- [Registro de control de calidad gravimétrico](REGISTRO_CONTROL_CALIDAD_GRAVIMETRICO_2026-12-01.jpeg)
- [Cálculo de los indicadores](Calculos_SEN66_Comparacion_Gravimetrica.xlsx)
- [Gráfica de comparación](Comparacion_SEN66_Gravimetrico.png)

## 3. Variables registradas

| Variable | Unidad |
|---|---|
| PM2.5 | µg/m³ |
| Temperatura | °C |
| Humedad relativa | % |
| Fecha | — |
| Hora | — |

Los archivos del SEN66 contienen 1440 registros por punto, correspondientes a intervalos de un minuto durante las 24 horas de monitoreo.

## 4. Resultados gravimétricos

| Parámetro | P3 | P4 |
|---|---:|---:|
| Código de filtro | FM-05 | FSM-04 |
| Masa inicial (mg) | 150,3120 | 149,9340 |
| Masa final (mg) | 151,1126 | 150,6766 |
| Masa retenida (mg) | 0,8006 | 0,7426 |
| Volumen de aire (m³) | 24,000 | 24,000 |
| PM2.5 (µg/m³) | 33,36 | 30,94 |

Fuente: registros de control de calidad de Paz Laboratorios.

## 5. Procesamiento de datos

Las concentraciones promedio de 24 horas del SEN66 se calcularon a partir de los registros por minuto y se compararon con las concentraciones gravimétricas correspondientes a cada jornada.

Los indicadores utilizados fueron:

- Disponibilidad de datos (D).
- Sesgo medio (MBE).
- Error absoluto medio (MAE).
- Raíz del error cuadrático medio (RMSE).
- Error relativo absoluto.

Los archivos contienen 1440 registros por punto,
con intervalos consecutivos de un minuto, desde
las 00:00 hasta las 23:59 horas.

Las concentraciones promedio de 24 horas se calcularon
mediante la media aritmética de los registros por minuto,
considerando igual ponderación para cada registro.

| Parámetro | P3 | P4 |
|---|---:|---:|
| Registros esperados | 1440 | 1440 |
| Registros disponibles | 1440 | 1440 |
| Registros duplicados | 0 | 0 |
| Registros faltantes | 0 | 0 |
| Completitud (%) | 100 | 100 |

## 6. Resultados de la comparación

| Parámetro | P3 | P4 |
|---|---:|---:|
| SEN66 (µg/m³) | 30,38 | 28,09 |
| Gravimétrico (µg/m³) | 33,36 | 30,94 |
| Diferencia (µg/m³) | -2,98 | -2,85 |
| Error relativo (%) | 8,94 | 9,20 |
| Disponibilidad de registros por minuto (%) | 100 | 100 |

Considerando los dos pares de concentraciones diarias, se obtuvieron los siguientes indicadores:

| Indicador | Resultado (µg/m³) |
|---|---:|
| MBE | -2,91 |
| MAE | 2,91 |
| RMSE | 2,92 |

![Comparación SEN66 y método gravimétrico](Comparacion_SEN66_Gravimetrico.png)

## 7. Condiciones ambientales

| Punto | Variable | Promedio | Mínimo | Máximo |
|---|---|---:|---:|---:|
| P3 | Temperatura (°C) | 19,79 | 16,40 | 23,49 |
| P3 | Humedad relativa (%) | 54,64 | 46,06 | 64,96 |
| P4 | Temperatura (°C) | 19,50 | 15,60 | 24,21 |
| P4 | Humedad relativa (%) | 55,64 | 41,14 | 67,62 |

## 8. Alcance de la comparación

Los resultados corresponden a una jornada de monitoreo de 24 horas en cada punto. Los indicadores permiten cuantificar las diferencias entre ambos métodos durante los periodos evaluados, sin establecer una calibración del SEN66.

La trazabilidad metrológica y la incertidumbre de las concentraciones gravimétricas requieren confirmación documental.
