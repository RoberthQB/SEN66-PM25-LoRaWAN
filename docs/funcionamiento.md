# Funcionamiento del sistema de monitoreo SEN66

## 1. Descripción general

El programa desarrollado para Arduino Mega 2560 permite adquirir mediciones de PM2.5, temperatura y humedad relativa, registrar los datos en una tarjeta microSD y solicitar su transmisión mediante LoRaWAN.

## 2. Inicialización

Al encender el sistema, el programa configura las interfaces de comunicación e inicializa el sensor SEN66, el reloj DS3231, la tarjeta microSD y la pantalla LCD.

El módulo LA66 se comunica mediante UART y debe contar previamente con los parámetros necesarios para utilizar la red LoRaWAN.

## 3. Adquisición y almacenamiento

El Arduino solicita mediciones del SEN66 aproximadamente cada segundo.

El programa comprueba la validez de las lecturas y almacena los resultados en `PM25SEG.CSV`, incluyendo la fecha y hora proporcionadas por el DS3231.

Al finalizar cada minuto, calcula los promedios de PM2.5, temperatura y humedad relativa a partir de las lecturas válidas. Estos resultados se guardan en `PM25MIN.CSV`.

## 4. Procesamiento de diez minutos

El programa acumula las mediciones válidas correspondientes a ventanas completas de diez minutos.

La primera ventana parcial posterior al encendido se descarta para la transmisión. El procesamiento comienza en el siguiente límite de diez minutos del reloj.

Al finalizar cada ventana, el Arduino calcula los promedios y prepara un paquete LoRaWAN de siete bytes.

Si no existen muestras válidas durante una ventana completa, no se prepara un paquete.

## 5. Transmisión LoRaWAN

Los datos se envían al Dragino LA66 mediante comandos AT por UART.

El programa solicita un envío confirmado a través del puerto LoRaWAN 2 y posteriormente consulta el estado de confirmación mediante `AT+CFS=?`.

Los resultados de las confirmaciones se registran en `PDR.CSV`.

## 6. Visualización local

La pantalla LCD de 20×4 muestra de manera alternada:

- Mediciones de PM2.5, temperatura y humedad relativa.
- Información del proyecto.
- Fecha, hora y estado de los módulos.

## 7. Continuidad del registro

El almacenamiento local permite conservar las mediciones disponibles aunque la transmisión inalámbrica presente dificultades.

El programa informa mediante el Monitor Serie los errores detectados durante la inicialización, adquisición y comunicación.

Los archivos CSV permiten revisar posteriormente la secuencia temporal y la disponibilidad de las mediciones.
