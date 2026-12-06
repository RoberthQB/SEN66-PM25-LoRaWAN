# Pruebas y evaluación del sistema de monitoreo de PM2.5

## 1. Descripción

La evaluación del sistema se organizó en cinco puntos de monitoreo de Arequipa, distribuidos en tres etapas: funcionamiento y almacenamiento, comparación de mediciones y comunicación LoRaWAN.

Durante las pruebas en P3 y P4, el Arduino Mega 2560 recibió alimentación mediante el puerto USB de una computadora portátil entre las 06:00 y las 18:00 horas. Durante las 12 horas restantes se utilizó el sistema de alimentación por baterías del nodo.

## 2. Puntos de evaluación

| Punto | Ubicación | Etapa |
|---|---|---|
| P1 | Óvalo Mariscal Castilla | Funcionamiento y almacenamiento |
| P2 | Avenida Independencia | Funcionamiento y almacenamiento |
| P3 | Fundo Maldonado, Socabaya | Comparación gravimétrica |
| P4 | Fundo Santa Marta, Socabaya | Comparación gravimétrica |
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

La comparación de las concentraciones de PM2.5 se realizó durante periodos de 24 horas en el Fundo Maldonado y el Fundo Santa Marta.

El nodo SEN66 se instaló sobre el gabinete del instrumento gravimétrico mediante cinta adhesiva de doble cara, a una altura aproximada de 1 m respecto al suelo. La separación entre las entradas de aire de ambos instrumentos se estimó entre 0,6 y 0,7 m.

La disposición de los instrumentos se presenta en el [registro fotográfico de la instalación](../imagenes/Instalacion_SEN66_Gravimetrico.jpeg).

Para cada punto se analizaron 1440 registros del SEN66, correspondientes a intervalos de un minuto, y una concentración gravimétrica de 24 horas.

| Punto | SEN66 (µg/m³) | Gravimétrico (µg/m³) | Error relativo (%) |
|---|---:|---:|---:|
| P3 | 30,38 | 33,36 | 8,94 |
| P4 | 28,09 | 30,94 | 9,20 |

Los indicadores obtenidos considerando los dos pares de concentraciones diarias fueron:

| Indicador | Resultado (µg/m³) |
|---|---:|
| MBE | -2,91 |
| MAE | 2,91 |
| RMSE | 2,92 |

Las concentraciones gravimétricas se sustentan en los registros de control de calidad del laboratorio, los cuales incluyen las masas de los filtros y el volumen de aire muestreado.

Los registros experimentales, los documentos de respaldo y los cálculos se encuentran en [P3_P4_Comparacion](../datos_ejemplo/P3_P4_Comparacion/).

## 5. Comunicación LoRaWAN: P5

La prueba de comunicación se consideró para el 18 de noviembre de 2026, entre las 07:30 y las 16:30 horas.

En el CSV disponible se identificaron 54 mensajes con intervalos consecutivos de diez minutos, desde las 07:40 hasta las 16:30 horas.

Considerando preliminarmente 55 transmisiones, se obtiene:

**PDR = (54 / 55) × 100 = 98,18 %**

## 6. Archivos de respaldo

Los archivos de las tres etapas se encuentran organizados en [datos_ejemplo](../datos_ejemplo/).

Las fotografías del prototipo, los puntos de monitoreo y el instrumento TISCH se encuentran en [imagenes](../imagenes/).

Estos recursos permiten revisar los procedimientos de análisis y la documentación disponible de las pruebas.
