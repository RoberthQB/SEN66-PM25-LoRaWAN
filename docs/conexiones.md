# Conexiones del sistema SEN66–LoRaWAN

## 1. Descripción general

El Arduino Mega 2560 conecta el sensor SEN66, el RTC DS3231, la pantalla LCD, el módulo microSD y el Dragino LA66 mediante interfaces I2C, SPI y UART.

Las conexiones de comunicación se resumen de acuerdo con la configuración utilizada en el programa Arduino.

## 2. Conexiones principales

| Componente | Interfaz | Conexión con Arduino Mega 2560 |
|---|---|---|
| SEN66 | I2C | SDA: D20; SCL: D21 |
| DS3231 | I2C | SDA: D20; SCL: D21 |
| LCD 20×4 | I2C | SDA: D20; SCL: D21 |
| Módulo microSD | SPI | MISO: D50; MOSI: D51; SCK: D52; CS: D49 |
| Dragino LA66 | UART mediante SoftwareSerial | RX de Arduino: D10; TX de Arduino: D11 |

## 3. Configuración de comunicación

| Parámetro | Valor |
|---|---|
| Dirección I2C del SEN66 | `0x6B` |
| Dirección I2C de la LCD | `0x27` |
| Pin CS de microSD | `49` |
| UART del LA66 | `9600` baudios |
| Monitor Serie | `115200` baudios |

En la comunicación UART, la señal TX del LA66 se dirige a la entrada RX del Arduino y la señal RX del LA66 recibe los datos transmitidos desde el Arduino, de acuerdo con la configuración física del shield.

## 4. Consideraciones de conexión

Antes de energizar el sistema se deben comprobar las conexiones, las tensiones admitidas por cada módulo y la referencia común de alimentación.

La configuración de alimentación debe corresponder al diseño eléctrico implementado y a las especificaciones de los componentes.

## 5. Esquema eléctrico del sistema

El esquema eléctrico actualizado del nodo SEN66
se encuentra disponible en el siguiente archivo:

[Esquema eléctrico SEN66-LoRaWAN](../diagramas/Esquema_Electrico_SEN66_LoRaWAN.jpg)

## 6. Correspondencia con el firmware

El esquema eléctrico representa la arquitectura del nodo de monitoreo SEN66 y las interfaces de comunicación consideradas en el firmware disponible.

La verificación física de las conexiones, los niveles eléctricos y el sistema de alimentación requiere comprobación técnica del montaje experimental.
