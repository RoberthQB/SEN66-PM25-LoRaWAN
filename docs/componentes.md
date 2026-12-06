# Componentes del sistema SEN66-PM25-LoRaWAN

## 1. Descripción general

El sistema de monitoreo de material particulado fino (PM2.5) está compuesto por un sensor Sensirion SEN66, un Arduino Mega 2560, un reloj en tiempo real DS3231, un módulo de almacenamiento microSD, una pantalla LCD 20×4 y un módulo Dragino LA66 para la comunicación LoRaWAN.

El sistema permite adquirir mediciones ambientales, procesarlas, almacenarlas localmente y transmitirlas hacia The Things Network (TTN) mediante una puerta de enlace Dragino LPS8N.

## 2. Componentes principales

| Componente | Características principales | Función en el sistema |
|---|---|---|
| Sensirion SEN66 | Sensor ambiental con interfaz I²C y alimentación nominal de 3,3 V. | Medición de PM2.5, temperatura y humedad relativa. |
| Arduino Mega 2560 | Microcontrolador ATmega2560, 16 MHz y lógica de 5 V. | Adquisición, procesamiento y control del sistema. |
| RTC DS3231 | Reloj en tiempo real con interfaz I²C y respaldo mediante batería. | Registro de fecha y hora de las mediciones. |
| Módulo microSD | Almacenamiento extraíble mediante interfaz SPI. | Registro local de mediciones y eventos en archivos CSV. |
| Pantalla LCD 20×4 | Pantalla de cuatro filas y veinte caracteres, con interfaz I²C. | Visualización de las mediciones y del estado del sistema. |
| Dragino LA66 LoRaWAN Shield | Módulo de comunicación LoRaWAN mediante comandos AT e interfaz UART. | Transmisión inalámbrica de los datos procesados. |
| Dragino LPS8N | Gateway LoRaWAN con conectividad Ethernet y Wi-Fi. | Recepción de los paquetes LoRaWAN y comunicación con TTN. |
| Sistema de alimentación | Baterías de ion-litio, protección eléctrica y regulación de voltaje. | Suministro de energía a los componentes del prototipo. |

## 3. Características y funciones

### 3.1. Sensor Sensirion SEN66

El SEN66 es un sensor ambiental que integra la medición de material particulado, temperatura, humedad relativa y otros parámetros de calidad del aire. Permite obtener concentraciones de PM1, PM2.5, PM4 y PM10, además de otras variables ambientales.

En este proyecto se utilizan principalmente las mediciones de PM2.5, temperatura y humedad relativa. La comunicación con el Arduino Mega 2560 se realiza mediante el protocolo I²C.

**Características principales:**

- Fabricante: Sensirion.
- Modelo: SEN66.
- Interfaz de comunicación: I²C.
- Alimentación: 3,15–3,6 V.
- Variables utilizadas: PM2.5, temperatura y humedad relativa.
- Concentración de PM2.5 expresada en µg/m³.
- Temperatura expresada en °C.
- Humedad relativa expresada en %.

### 3.2. Arduino Mega 2560

El Arduino Mega 2560 funciona como unidad principal de adquisición y procesamiento de las mediciones. Está basado en el microcontrolador ATmega2560 y dispone de interfaces para conectar los módulos del sistema.

**Características principales:**

- Microcontrolador: ATmega2560.
- Frecuencia de funcionamiento: 16 MHz.
- Tensión de funcionamiento: 5 V.
- Pines digitales: 54.
- Entradas analógicas: 16.
- Puertos UART de hardware: 4.
- Memoria Flash: 256 KB.
- Memoria SRAM: 8 KB.

El Arduino coordina la lectura del SEN66, la obtención de fecha y hora, el almacenamiento en microSD, la visualización en pantalla y la comunicación con el LA66.

### 3.3. Reloj en tiempo real DS3231

El DS3231 es un reloj en tiempo real que incorpora compensación de temperatura para mantener la precisión de la fecha y hora.

Se comunica mediante I²C y permite conservar la información temporal durante interrupciones de alimentación, utilizando una fuente de respaldo.

En el sistema proporciona las marcas de tiempo asociadas a los registros almacenados en la tarjeta microSD.

### 3.4. Módulo microSD

El módulo microSD permite almacenar las mediciones de manera local, sin depender de la disponibilidad de la red LoRaWAN.

Se comunica con el Arduino mediante la interfaz SPI y utiliza archivos CSV para organizar los registros.

En el programa de monitoreo se consideran los siguientes archivos:

| Archivo | Contenido |
|---|---|
| `PM25SEG.CSV` | Lecturas individuales del SEN66. |
| `PM25MIN.CSV` | Promedios calculados por minuto. |
| `PM25_10M.CSV` | Promedios correspondientes a ventanas de diez minutos, en la versión de código que incorpora este registro. |
| `LORA.CSV` | Solicitudes y eventos de comunicación, en la versión de código que incorpora este registro. |

### 3.5. Pantalla LCD 20×4

La pantalla LCD permite visualizar las mediciones y el estado de funcionamiento del nodo.

**Características principales:**

- Capacidad: 20 caracteres por fila y 4 filas.
- Interfaz: I²C mediante adaptador.
- Dirección utilizada en el proyecto: `0x27`.

La pantalla presenta información de las mediciones ambientales, fecha, hora y estado de los módulos, según las funciones implementadas en el programa.

### 3.6. Módulo Dragino LA66 LoRaWAN Shield

El Dragino LA66 permite incorporar comunicación LoRaWAN al sistema mediante comandos AT enviados desde el Arduino.

**Características principales:**

- Protocolo: LoRaWAN 1.0.3.
- Comunicación con el microcontrolador: UART-TTL.
- Nivel lógico del módulo: 3,3 V.
- Compatibilidad con diferentes planes regionales de frecuencia.
- Conector para antena externa.
- Compatibilidad con activación OTAA.

En el proyecto, el LA66 se utiliza para transmitir los promedios ambientales hacia el gateway LoRaWAN. La configuración regional y los parámetros de red deben corresponder al firmware instalado y a la configuración de TTN.

### 3.7. Gateway Dragino LPS8N

El Dragino LPS8N es una puerta de enlace LoRaWAN que recibe los paquetes transmitidos por el LA66 y los reenvía hacia un servidor de red mediante una conexión IP.

**Características principales:**

- Gateway LoRaWAN.
- Concentrador LoRa SX1302.
- Conectividad Ethernet y Wi-Fi.
- Configuración mediante interfaz web.
- Compatibilidad con diferentes planes de frecuencia LoRaWAN.

En este proyecto, el gateway permite comunicar el nodo sensor con The Things Network (TTN), donde se pueden verificar los paquetes recibidos.

### 3.8. Sistema de alimentación

El sistema de alimentación comprende las baterías, el circuito de protección, los reguladores de voltaje y el interruptor general.

El esquema de alimentación del prototipo representa dos baterías de ion-litio tipo 18650 de 3,7 V nominales cada una, un módulo de protección BMS 2S y conversores DC-DC para obtener las tensiones requeridas por los componentes.

Las funciones principales son:

- Proporcionar energía al nodo durante el monitoreo.
- Mantener tensiones adecuadas para los diferentes módulos.
- Incorporar protección eléctrica en el sistema de baterías.
- Permitir el encendido y apagado del equipo mediante un interruptor.

Los niveles de alimentación y de las señales de comunicación deben corresponder a las especificaciones de cada componente, especialmente en las interfaces entre dispositivos de 5 V y 3,3 V.

## 4. Integración de los componentes

El funcionamiento general del sistema se desarrolla mediante la siguiente secuencia:

1. El SEN66 obtiene las mediciones de PM2.5, temperatura y humedad relativa.
2. El Arduino Mega 2560 adquiere y procesa las lecturas.
3. El DS3231 proporciona la fecha y hora de los registros.
4. La tarjeta microSD almacena las mediciones y los promedios.
5. La pantalla LCD muestra las mediciones y el estado del sistema.
6. El módulo LA66 solicita la transmisión de los datos mediante LoRaWAN.
7. El gateway LPS8N recibe los paquetes y los comunica a TTN.

## 5. Documentación técnica

- [Sensirion SEN66](https://sensirion.com/products/catalog/SEN66)
- [Arduino Mega 2560](https://docs.arduino.cc/hardware/mega-2560/)
- [DS3231 – Analog Devices](https://www.analog.com/en/products/ds3231.html)
- [Dragino LA66 LoRaWAN Shield](https://wiki.dragino.com/docs/LoRaWAN-End-Node/lora-modules-accessories/la66-lorawan-shield/)
- [Dragino LPS8N](https://www.dragino.com/products/lora-lorawan-gateway/item/200-lps8n.html)


## 6. Presupuesto del sistema

### 6.1. Nodo de monitoreo

| Componente | Cantidad | Precio unitario (USD) | Total (USD) |
|---|---:|---:|---:|
| Arduino Mega 2560 | 1 | 18,85 | 18,85 |
| Sensirion SEN66 | 1 | 82,38 | 82,38 |
| Cable GHR-06V-S | 2 | 3,58 | 7,16 |
| Dragino LA66 Shield | 1 | 26,64 | 26,64 |
| Antena LoRa GWS | 1 | 3,61 | 3,61 |
| RTC DS3231 | 1 | 2,33 | 2,33 |
| Lector microSD | 1 | 2,33 | 2,33 |
| Tarjeta microSD de 8 GB | 1 | 13,07 | 13,07 |
| LCD 20×4 | 1 | 30,00 | 30,00 |
| Interruptor general | 1 | 0,29 | 0,29 |
| Batería Li-ion 18650 (3,7 V) | 2 | 2,90 | 5,80 |
| Protector para baterías BMS 2S | 1 | 1,74 | 1,74 |
| Regulador de 5 V | 1 | 1,45 | 1,45 |
| Regulador de 3,3 V | 1 | 1,45 | 1,45 |
| Cable de conexión | 2 m | 0,29/m | 0,58 |
| Placa de circuito impreso | 1 | 0,87 | 0,87 |
| Carcasa del nodo | 1 | 4,36 | 4,36 |
| **Costo total del nodo** | | | **202,91** |

### 6.2. Infraestructura de comunicación

| Componente | Cantidad | Precio unitario (USD) | Total (USD) |
|---|---:|---:|---:|
| Gateway Dragino LPS8N | 1 | 163,20 | 163,20 |
| **Total** | | | **163,20** |

### 6.3. Presupuesto total

| Concepto | Costo (USD) |
|---|---:|
| Nodo de monitoreo | 202,91 |
| Infraestructura de comunicación | 163,20 |
| **Costo total del sistema** | **366,11** |

Los precios en soles se convirtieron a dólares utilizando el tipo de cambio venta de la SBS del 19 de noviembre de 2026 (S/ 3,442 por USD 1).

El presupuesto comprende los componentes y materiales utilizados en la implementación del sistema. No incluye mano de obra, mantenimiento ni costos operativos.

El costo del gateway se presenta por separado, debido a que puede gestionar la comunicación de múltiples nodos LoRaWAN.
