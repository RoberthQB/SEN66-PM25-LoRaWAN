# Instalación y puesta en funcionamiento

## 1. Requisitos

Para utilizar el código del sistema se requiere:

- Arduino Mega 2560.
- Arduino IDE.
- Sensor Sensirion SEN66.
- RTC DS3231.
- Módulo y tarjeta microSD.
- Pantalla LCD I2C de 20×4.
- Dragino LA66 LoRaWAN Shield.
- Sistema de alimentación compatible con los componentes.

Para transmitir datos también se requiere una configuración LoRaWAN compatible y acceso a una red que permita recibir los mensajes.

## 2. Bibliotecas de Arduino

El programa utiliza las bibliotecas:

- `Wire.h`
- `SPI.h`
- `SD.h`
- `SoftwareSerial.h`
- `SensirionI2cSen66.h`
- `LiquidCrystal_I2C.h`
- `RTClib.h`

Las bibliotecas externas deben instalarse en el entorno Arduino antes de compilar el programa.

## 3. Preparación del programa

1. Abrir Arduino IDE.
2. Seleccionar la placa **Arduino Mega 2560**.
3. Abrir el programa `Monitoreo_SEN66_LA66_PDR.ino`, disponible en la carpeta [codigo](../codigo/).
4. Seleccionar el puerto correspondiente al Arduino.
5. Compilar el programa y comprobar que no aparezcan errores.
6. Cargar el programa en la placa.

## 4. Verificación inicial

Después de cargar el programa, abrir el Monitor Serie a **115200 baudios**.

Revisar los mensajes de inicialización del RTC, la microSD y el sensor SEN66.

Comprobar que se muestran lecturas de PM2.5, temperatura y humedad relativa.

Verificar que la pantalla LCD presenta los datos y que la tarjeta microSD contiene los archivos generados.

## 5. Verificación de la comunicación

Comprobar que el módulo LA66 dispone de una configuración LoRaWAN compatible con la red utilizada.

Los mensajes transmitidos pueden consultarse en la plataforma The Things Network (TTN), mediante la aplicación y el dispositivo registrados para la prueba.

La recepción de mensajes debe comprobarse directamente en TTN y no solamente mediante los mensajes del Monitor Serie.

## 6. Consideraciones

Antes de iniciar el monitoreo es necesario comprobar la fecha y hora del reloj DS3231.

Si el reloj informa una pérdida de alimentación, el programa puede ajustarlo con la fecha y hora de compilación. Por ello, se debe verificar su configuración antes de utilizar los registros en el análisis.

Las conexiones y la alimentación del sistema deben corresponder al esquema eléctrico documentado y a las especificaciones de los módulos.
