# Código fuente del sistema de monitoreo PM2.5 con SEN66 y LoRaWAN

## 1. Descripción general

Esta carpeta contiene el código fuente desarrollado para el sistema de monitoreo de material particulado fino (PM2.5), basado en el sensor Sensirion SEN66 y la plataforma Arduino Mega 2560.

El programa permite adquirir mediciones de PM2.5, temperatura y humedad relativa, almacenar los registros en una tarjeta microSD y transmitir promedios de 10 minutos mediante el módulo Dragino LA66 LoRaWAN Shield hacia The Things Network (TTN).

El sistema también incorpora un reloj DS3231 para registrar la fecha y hora de las mediciones y una pantalla LCD de 20×4 para visualizar los datos durante su funcionamiento.

## 2. Archivo principal

**Monitoreo_SEN66_LA66_PDR_confirmado.ino**

Programa desarrollado para Arduino Mega 2560 que integra las funciones de adquisición, procesamiento, almacenamiento y comunicación inalámbrica.

## 3. Funcionamiento del programa

El código realiza las siguientes operaciones:

1. Inicializa el sensor SEN66, el reloj DS3231, la tarjeta microSD, la pantalla LCD y la comunicación UART con el módulo LA66.
2. Adquiere las mediciones del SEN66 aproximadamente cada segundo.
3. Registra las lecturas en la tarjeta microSD junto con la fecha y hora correspondiente.
4. Calcula promedios por minuto a partir de las muestras válidas.
5. Calcula promedios de PM2.5, temperatura y humedad relativa para ventanas completas de 10 minutos.
6. Prepara un paquete de 7 bytes con los valores promediados para su transmisión mediante LoRaWAN.
7. Solicita el envío de los paquetes mediante el módulo LA66 y registra el resultado de las confirmaciones ACK.
8. Muestra las mediciones disponibles en la pantalla LCD y los mensajes de funcionamiento en el Monitor Serie.

## 4. Archivos generados en la tarjeta microSD

El programa crea tres archivos CSV:

| Archivo | Descripción |
|---|---|
| `PM25SEG.CSV` | Registros individuales de PM2.5, temperatura, humedad relativa, fecha, hora y estado de validez de la lectura. |
| `PM25MIN.CSV` | Promedios de las mediciones por minuto y número de muestras válidas. |
| `PDR.CSV` | Registro de los envíos aceptados por el módulo LA66, las confirmaciones ACK y los porcentajes calculados. |

Los promedios de 10 minutos se utilizan para preparar los paquetes LoRaWAN y no se almacenan en un archivo CSV independiente en esta versión del programa.

## 5. Comunicación LoRaWAN

La transmisión de datos se realiza mediante el Dragino LA66 LoRaWAN Shield, conectado al Arduino Mega 2560 a través de una interfaz UART.

El programa utiliza el comando `AT+SENDB` para solicitar transmisiones confirmadas y consulta `AT+CFS=?` para obtener el estado de confirmación.

Los paquetes contienen la siguiente información:

| Campo | Tamaño |
|---|---|
| Concentración de PM2.5 | 2 bytes |
| Temperatura | 2 bytes |
| Humedad relativa | 2 bytes |
| Número de minutos válidos | 1 byte |
| **Total** | **7 bytes** |

Las concentraciones de PM2.5, la temperatura y la humedad relativa se codifican multiplicando los valores por 10. Los datos se transmiten mediante el puerto LoRaWAN 2.

El último byte representa la cantidad de minutos válidos dentro de cada ventana de 10 minutos.

El módulo LA66 debe contar previamente con la configuración regional y los parámetros de conexión necesarios para utilizar la red LoRaWAN.

## 6. Registro del PDR

El programa incluye un archivo denominado `PDR.CSV`, destinado a registrar los resultados de las transmisiones confirmadas.

El cálculo implementado en el firmware relaciona el número de confirmaciones ACK recibidas con el número de comandos de transmisión aceptados por el módulo LA66.

Este indicador permite analizar el comportamiento de las confirmaciones de comunicación. Para determinar la tasa de entrega de paquetes recibidos en TTN, es necesario comparar los registros de transmisión efectiva con los mensajes únicos recibidos en la plataforma.

## 7. Bibliotecas utilizadas

Para compilar el programa en Arduino IDE se requieren las siguientes bibliotecas:

- `Wire.h`: comunicación I2C.
- `SPI.h`: comunicación SPI.
- `SD.h`: almacenamiento en tarjeta microSD.
- `SoftwareSerial.h`: comunicación UART con el módulo LA66.
- `SensirionI2cSen66.h`: comunicación con el sensor SEN66.
- `LiquidCrystal_I2C.h`: control de la pantalla LCD.
- `RTClib.h`: manejo del reloj DS3231.

También se utilizan bibliotecas estándar de C/C++ para operaciones matemáticas y procesamiento de datos.

## 8. Configuración principal

| Componente | Configuración |
|---|---|
| Microcontrolador | Arduino Mega 2560 |
| Sensor | Sensirion SEN66 |
| Comunicación SEN66 | I2C |
| Reloj | DS3231 |
| Pantalla | LCD 20×4, dirección 0x27 |
| Almacenamiento | microSD, pin CS 49 |
| Comunicación LoRaWAN | Dragino LA66 |
| UART del LA66 | RX D10 / TX D11 del Arduino |
| Velocidad UART LA66 | 9600 baudios |
| Monitor Serie | 115200 baudios |
| Adquisición programada | 1 segundo |
| Promedio local | 1 minuto |
| Intervalo de transmisión | 10 minutos |
| Puerto LoRaWAN | 2 |

## 9. Instrucciones de uso

1. Instalar Arduino IDE y seleccionar la placa Arduino Mega 2560.
2. Instalar las bibliotecas necesarias para el funcionamiento del programa.
3. Conectar los módulos de acuerdo con el esquema eléctrico del sistema.
4. Configurar previamente el módulo LA66 para la red LoRaWAN correspondiente.
5. Abrir el archivo [Monitoreo_SEN66_LA66_PDR.ino](Monitoreo_SEN66_LA66_PDR.ino).
6. Compilar y cargar el programa en el Arduino Mega 2560.
7. Abrir el Monitor Serie a 115200 baudios para verificar la inicialización y las mediciones.
8. Comprobar los registros almacenados en la tarjeta microSD.
9. Verificar la recepción de los mensajes transmitidos en The Things Network (TTN).

Antes de iniciar una prueba de monitoreo, se debe verificar que la fecha y hora del DS3231 sean correctas.

## 10. Aplicación del código

Este programa forma parte del proyecto de investigación **«Desarrollo y evaluación de un sistema de bajo costo para la medición de PM2.5 basado en el sensor SEN66»**, desarrollado en la Escuela Profesional de Ingeniería Electrónica de la Universidad Nacional de San Agustín de Arequipa.

El código se publica con fines de documentación académica y para facilitar la consulta de la arquitectura y el funcionamiento del sistema de monitoreo.
