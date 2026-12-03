# Pruebas y evaluación del sistema de monitoreo de PM2.5

## 1. Descripción

La evaluación del sistema se organizó en cinco puntos de monitoreo de Arequipa, distribuidos en tres etapas: funcionamiento y almacenamiento, comparación de mediciones y comunicación LoRaWAN.

## 2. Puntos de evaluación

| Punto | Ubicación | Etapa |
|---|---|---|
| P1 | Óvalo Mariscal Castilla | Funcionamiento y almacenamiento |
| P2 | Avenida Independencia | Funcionamiento y almacenamiento |
| P3 | Fundo Maldonado, Socabaya | Comparación SEN66–TISCH |
| P4 | Fundo Santa Martha, Socabaya | Comparación SEN66–TISCH |
| P5 | Avenida Ejército | Comunicación LoRaWAN |

## 3. Funcionamiento y almacenamiento: P1 y P2

Se analizaron los archivos procesados correspondientes a periodos de ocho horas, entre las 08:00 y las 16:00 horas.

Cada archivo contiene 2880 registros, distribuidos en intervalos de diez segundos.

Los resultados estadísticos fueron:

| Punto | Promedio PM2.5 (µg/m³) | Desviación estándar (µg/m³) |
|---|---:|---:|
| P1 | 37,90 | 5,83 |
| P2 | 40,02 | 5,37 |

Los archivos procesados presentaron una completitud del 100 %. Este resultado corresponde a los datos disponibles a intervalos de diez segundos y no sustituye la verificación de los registros originales adquiridos cada segundo.

## 4. Comparación de mediciones: P3 y P4

Se analizaron periodos de catorce horas, comprendidos entre las 06:00 y las 20:00 horas.

Para cada punto se utilizaron 840 registros del SEN66 y 84 valores de los archivos TISCH. Las mediciones del SEN66 se agruparon en promedios de diez minutos.

| Punto | SEN66 promedio (µg/m³) | TISCH promedio (µg/m³) | MBE (µg/m³) | MAE (µg/m³) | RMSE (µg/m³) |
|---|---:|---:|---:|---:|---:|
| P3 | 30,79 | 33,38 | -2,59 | 2,98 | 3,57 |
| P4 | 28,37 | 30,96 | -2,58 | 2,97 | 3,56 |

Los resultados corresponden a una comparación descriptiva de los registros disponibles.

Para establecer una validación gravimétrica se requiere contar con los datos de masa de los filtros y el volumen de aire muestreado.

## 5. Comunicación LoRaWAN: P5

La prueba de comunicación se consideró para el 18 de noviembre de 2026, entre las 07:30 y las 16:30 horas.

En el CSV disponible se identificaron 54 mensajes con intervalos consecutivos de diez minutos, desde las 07:40 hasta las 16:30 horas.

Considerando preliminarmente 55 transmisiones, se obtiene:

**PDR = (54 / 55) × 100 = 98,18 %**

## 6. Archivos de respaldo

Los archivos de las tres etapas se encuentran organizados en [datos_ejemplo](../datos_ejemplo/).

Las fotografías del prototipo, los puntos de monitoreo y el instrumento TISCH se encuentran en [imagenes](../imagenes/).

Estos recursos permiten revisar los procedimientos de análisis y la documentación disponible de las pruebas.
