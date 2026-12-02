
# Diagramas del sistema SEN66-PM25-LoRaWAN

Esta carpeta contiene los diagramas técnicos del sistema de bajo costo desarrollado para el monitoreo de material particulado fino (PM2.5) mediante el sensor SEN66. Se presentan la arquitectura general, las conexiones eléctricas y el funcionamiento del programa de adquisición, almacenamiento y transmisión de datos.

## 1. Arquitectura general del sistema

![Arquitectura general del sistema](Arquitectura%20de%20sistema.png)

**Figura 1. Arquitectura general del sistema de monitoreo de PM2.5.**

La arquitectura presenta los componentes principales del sistema: sensor SEN66, Arduino Mega 2560, reloj DS3231, tarjeta microSD, pantalla LCD 20×4 y módulo Dragino LA66. También muestra la alimentación eléctrica del prototipo y la transmisión de datos mediante LoRaWAN hacia el gateway LPS8N y The Things Network (TTN).

## 2. Diagrama de conexiones

![Diagrama de conexiones](Conexion%20componentes.jpeg)

**Figura 2. Diagrama esquemático de conexiones del prototipo.**

El diagrama muestra las conexiones eléctricas y de comunicación entre los componentes del sistema. El SEN66, el DS3231 y la pantalla LCD utilizan comunicación I2C; la tarjeta microSD emplea SPI y el módulo Dragino LA66 se comunica mediante UART. También se representan los elementos de alimentación, protección y regulación de voltaje.

## 3. Diagrama de flujo del programa

![Diagrama de flujo del programa](Diagrama%20de%20flujo.png)

**Figura 3. Diagrama de flujo del programa de adquisición, almacenamiento y transmisión de datos.**

El programa inicia con la configuración de los componentes y continúa con la lectura del SEN66 cada segundo, obteniendo las concentraciones de PM2.5, temperatura y humedad relativa. Las mediciones se verifican y almacenan en la tarjeta microSD con fecha y hora.

Posteriormente, se calculan promedios por minuto y por intervalos de diez minutos. Los resultados se almacenan localmente y se prepara un paquete de siete bytes para solicitar su transmisión mediante el módulo Dragino LA66.

Las solicitudes y respuestas del módulo se registran para facilitar la evaluación de la comunicación LoRaWAN y su posterior comparación con los mensajes recibidos en TTN.

## 4. Estado de los diagramas

Los diagramas documentan la arquitectura general, las conexiones eléctricas y el funcionamiento del sistema de monitoreo de PM2.5 basado en el sensor SEN66.

La configuración de los componentes y los procesos de adquisición, almacenamiento y transmisión corresponden al diseño del prototipo desarrollado.
