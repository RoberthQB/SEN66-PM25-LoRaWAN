# Comunicación LoRaWAN del sistema SEN66

## 1. Descripción

El sistema utiliza el módulo Dragino LA66 LoRaWAN Shield para transmitir información de PM2.5, temperatura y humedad relativa hacia The Things Network (TTN).

El Arduino Mega 2560 prepara los datos y se comunica con el LA66 mediante comandos AT a través de UART.

## 2. Arquitectura de comunicación

La comunicación comprende los siguientes elementos:

**SEN66 → Arduino Mega 2560 → Dragino LA66 → Gateway LoRaWAN → TTN**

El Arduino calcula los promedios correspondientes a ventanas completas de diez minutos y prepara un paquete de siete bytes para su transmisión.

El gateway Dragino LPS8N constituye la puerta de enlace considerada en el proyecto.

## 3. Configuración del módulo LA66

El programa utiliza los siguientes parámetros:

| Parámetro | Valor |
|---|---|
| Comunicación con Arduino | UART mediante SoftwareSerial |
| Velocidad de comunicación | 9600 baudios |
| Intervalo de transmisión programado | 10 minutos |
| Puerto LoRaWAN | 2 |
| Tamaño del paquete | 7 bytes |
| Tipo de envío | Confirmado |

El programa solicita el envío mediante el comando:

`AT+SENDB=01,2,7,<payload>`

La configuración de identificación del dispositivo, las claves OTAA, el plan regional y los canales deben establecerse previamente en el LA66 y ser compatibles con el gateway y TTN.

No deben publicarse claves privadas ni credenciales de acceso.

## 4. Decodificación de mensajes

Los paquetes incluyen los promedios de PM2.5, temperatura y humedad relativa, junto con el número de minutos válidos de la ventana.

El decodificador correspondiente se encuentra en [ttn_decoder.js](ttn_decoder.js).

La estructura de los datos recibidos debe coincidir con la versión del firmware utilizada durante la transmisión.

## 5. Evaluación de comunicación

El programa consulta el estado ACK después de solicitar los envíos confirmados.

El archivo `PDR.CSV` registra los resultados de estas consultas. El porcentaje calculado en el archivo corresponde a confirmaciones ACK respecto a comandos de transmisión aceptados.

Para evaluar el PDR extremo a extremo se requiere contrastar el número de paquetes efectivamente transmitidos con los mensajes únicos recibidos en TTN.

## 6. Prueba P5

La evaluación de comunicación considerada en el artículo corresponde a la avenida Ejército (P5), el 18 de noviembre de 2026.

El archivo disponible contiene 54 mensajes registrados entre las 07:40 y las 16:30 horas, con intervalos de diez minutos.

Se obtuvo un PDR preliminar de 98,18 % considerando 55 transmisiones y 54 recepciones. 
Los datos correspondientes se encuentran en [P5_Comunicacion_LoRaWAN](../datos_ejemplo/P5_Comunicacion_LoRaWAN/).
