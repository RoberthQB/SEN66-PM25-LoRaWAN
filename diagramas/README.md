
# Diagramas del sistema SEN66-PM25-LoRaWAN

Esta carpeta contiene los diagramas técnicos del sistema de bajo costo desarrollado para el monitoreo de material particulado fino (PM2.5) mediante el sensor SEN66. Se presentan la arquitectura general, las conexiones eléctricas y el funcionamiento del programa de adquisición, almacenamiento y transmisión de datos.

## 1. Arquitectura general del sistema

![Arquitectura general del sistema](Arquitectura%20de%20sistema.png)

**Figura 1. Arquitectura general del sistema de monitoreo de PM2.5.**

La arquitectura presenta los componentes principales del sistema: sensor SEN66, Arduino Mega 2560, reloj DS3231, tarjeta microSD, pantalla LCD 20×4 y módulo Dragino LA66. También muestra la alimentación eléctrica del prototipo y la transmisión de datos mediante LoRaWAN hacia el gateway LPS8N y The Things Network (TTN).

## 2. Esquema eléctrico del sistema

![Esquema eléctrico del nodo](Esquema_Electrico_SEN66_LoRaWAN.jpg)

**Figura 2. Esquema eléctrico del nodo de monitoreo de PM2.5.**

El esquema representa el sistema de alimentación y las interfaces de comunicación entre el Arduino Mega 2560, el sensor SEN66, el RTC DS3231, la pantalla LCD, el módulo microSD y el Dragino LA66 LoRaWAN Shield.

La configuración de comunicación corresponde a la implementada en el firmware publicado. La verificación física del sistema de alimentación se encuentra pendiente.

## 3. Diagrama de flujo del programa

![Diagrama de flujo del programa](Diagrama%20de%20flujo.png)

**Figura 3. Diagrama de flujo del programa de adquisición, procesamiento, almacenamiento y transmisión de datos.**

El programa inicializa las interfaces y los componentes del nodo SEN66. La adquisición de mediciones se realiza con un intervalo nominal de un segundo, registrando los valores de PM2.5, temperatura, humedad relativa y su indicador de validez.

Los promedios por minuto se calculan considerando las muestras válidas. Los promedios correspondientes a ventanas de diez minutos se codifican en paquetes de 11 bytes para solicitar su transmisión mediante LoRaWAN.

El programa gestiona la comunicación con el módulo LA66 durante el monitoreo. Al cumplirse la duración programada de 15 horas, se inicia el cierre de la adquisición y el seguimiento de las transmisiones pendientes.

## 4. Estado de los diagramas

Los diagramas documentan la arquitectura general, las conexiones eléctricas y el funcionamiento del sistema de monitoreo de PM2.5 basado en el sensor SEN66.

La configuración de los componentes y los procesos de adquisición, almacenamiento y transmisión corresponden al diseño del prototipo desarrollado.
