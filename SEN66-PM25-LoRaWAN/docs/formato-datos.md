# Formatos de datos CSV

Los dos archivos descritos aquí corresponden a los nombres y encabezados presentes en el programa de referencia.

## Archivo `PM25SEG.CSV`

Encabezado exacto:

```csv
Fecha,Hora,PM2.5_ug_m3,Temperatura_C,Humedad_pct,Valido
```

| Columna | Descripción |
|---|---|
| `Fecha` | Fecha del DS3231, `AAAA-MM-DD` |
| `Hora` | Hora del DS3231, `HH:MM:SS` |
| `PM2.5_ug_m3` | Concentración de PM2.5 en µg/m³ |
| `Temperatura_C` | Temperatura en °C |
| `Humedad_pct` | Humedad relativa en % |
| `Valido` | `1` = pasa comprobaciones básicas; `0` = no válido |

En lecturas inválidas el programa escribe `NA,NA,NA,0`. No debe interpretarse `0` como concentración cero.

## Archivo `PM25MIN.CSV`

Encabezado exacto:

```csv
Fecha,Hora_inicio,PM2.5_prom,Temp_prom,Humedad_prom,N_validas
```

| Columna | Descripción |
|---|---|
| `Fecha` | Fecha del minuto |
| `Hora_inicio` | Hora inicial del minuto `HH:MM:SS` |
| `PM2.5_prom` | Promedio de PM2.5 de las muestras válidas, µg/m³ |
| `Temp_prom` | Promedio de temperatura, °C |
| `Humedad_prom` | Promedio de humedad relativa, % |
| `N_validas` | Número de muestras válidas incluidas en el promedio |

Si no hay muestras válidas, el programa escribe `NA` y `N_validas=0`.

## ¿Qué contienen los archivos de esta carpeta?

En `datos_ejemplo/` se incluyen **plantillas con encabezados, sin filas de mediciones**. No representan resultados, datos simulados ni pruebas terminadas.

## Criterios analíticos pendientes

La regla de completitud mínima para considerar válido un promedio todavía debe definirse en la metodología del artículo. No introducir un valor de 75 % u 80 % como si ya se hubiera adoptado.
