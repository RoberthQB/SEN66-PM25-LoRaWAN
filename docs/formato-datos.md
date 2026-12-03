# Formato y estructura de los datos

## 1. Descripción

El programa Arduino registra las mediciones del SEN66 en una tarjeta microSD mediante archivos CSV. También prepara los promedios de 10 minutos para transmitirlos mediante LoRaWAN.

## 2. Archivos de la microSD

### PM25SEG.CSV

Contiene las lecturas individuales del SEN66, con un intervalo programado de aproximadamente un segundo.

**Columnas:**

`Fecha,Hora,PM2.5_ug_m3,Temperatura_C,Humedad_pct,Valida`

El campo `Valida` indica si la lectura fue aceptada por el programa. Las lecturas inválidas se registran con el indicador `0` y los valores correspondientes se identifican mediante `NA`.

### PM25MIN.CSV

Contiene los promedios calculados al finalizar cada minuto del reloj DS3231.

**Columnas:**

`Fecha,Minuto,PM2.5_prom_ug_m3,Temperatura_prom_C,Humedad_prom_pct,N_validas`

El campo `N_validas` representa la cantidad de lecturas aceptadas durante el minuto correspondiente.

### PDR.CSV

Contiene el resultado de las consultas de confirmación realizadas al LA66 después de los comandos de transmisión aceptados.

**Columnas:**

`Fecha,Hora,N_Transmitidos_periodo,N_ACK_periodo,PDR_ventana_pct,Transmitidos_acumulados_desde_encendido,ACK_acumulados_desde_encendido,PDR_acumulado_pct,Estado`

En esta versión del programa, los porcentajes almacenados en `PDR.CSV` se calculan a partir de confirmaciones ACK y comandos de envío aceptados. No representan necesariamente el porcentaje de paquetes únicos recibidos en TTN.

## 3. Formato del paquete LoRaWAN

El programa prepara un paquete de siete bytes:

| Bytes | Variable | Codificación |
|---|---|---|
| 1–2 | PM2.5 | Entero de 16 bits sin signo, multiplicado por 10 |
| 3–4 | Temperatura | Entero de 16 bits con signo, multiplicado por 10 |
| 5–6 | Humedad relativa | Entero de 16 bits sin signo, multiplicado por 10 |
| 7 | Minutos válidos | Número de minutos con lecturas válidas dentro de la ventana de 10 minutos |

Los campos de 16 bits se codifican con el byte más significativo primero.

El puerto LoRaWAN utilizado es el **2**.

## 4. Procesamiento de datos

El promedio de cada minuto se calcula a partir de las lecturas válidas disponibles.

Para las ventanas de diez minutos, el programa acumula las lecturas válidas y calcula un promedio considerando el total de muestras aceptadas.

En esta versión del código, los promedios de diez minutos se preparan para su transmisión, pero no se almacenan en un archivo `PM25_10M.CSV`.

## 5. Archivos del estudio

Los registros utilizados en los análisis de P1–P5 se encuentran organizados en la carpeta [datos_ejemplo](../datos_ejemplo/). Los archivos procesados deben distinguirse de los archivos originales generados por el nodo.
