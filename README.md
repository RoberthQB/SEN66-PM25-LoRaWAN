
# Sistema de monitoreo de PM2.5 basado en SEN66

## Descripción del proyecto

Este proyecto comprende el desarrollo de un sistema de bajo costo para el monitoreo de material particulado fino (PM2.5) en Arequipa, Perú.

El sistema integra un sensor SEN66 y un Arduino Mega 2560 para adquirir mediciones de PM2.5, temperatura y humedad relativa. Los datos se almacenan en una tarjeta microSD, utilizando un reloj DS3231 para registrar la fecha y hora de cada medición.

Asimismo, se contempla el cálculo de promedios por minuto y la transmisión inalámbrica de datos mediante un módulo Dragino LA66 LoRaWAN hacia la plataforma The Things Network (TTN).

## Componentes principales

- Arduino Mega 2560
- Sensor Sensirion SEN66
- Módulo Dragino LA66 LoRaWAN Shield
- Gateway Dragino LPS8N
- Reloj en tiempo real DS3231
- Módulo microSD
- Pantalla LCD 20x4 I2C

## Funcionamiento del sistema

1. El SEN66 realiza las mediciones de PM2.5, temperatura y humedad relativa.
2. El Arduino Mega 2560 adquiere las mediciones mediante I2C.
3. Los registros se almacenan en una tarjeta microSD con fecha y hora.
4. Se calculan los promedios de las mediciones por minuto.
5. El módulo Dragino LA66 permite transmitir los datos mediante LoRaWAN hacia TTN.

## Contenido del repositorio

- Código fuente desarrollado en Arduino IDE.
- Diagramas de arquitectura y conexiones.
- Documentación técnica del sistema.
- Archivos de datos de ejemplo.
- Videos demostrativos de las pruebas de funcionamiento.

## Estado del proyecto

Sistema en desarrollo y evaluación experimental.
