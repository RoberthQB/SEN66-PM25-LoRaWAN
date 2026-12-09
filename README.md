# Sistema de monitoreo de PM2.5 basado en el sensor SEN66

**Proyecto:** Desarrollo y evaluación de un sistema de bajo costo para el monitoreo de PM2.5 basado en el sensor SEN66 y comunicación LoRaWAN.

**Autores:** Adailton Javier Aguilar Concha y Roberth Quispe Bustamante.

**Institución:** Universidad Nacional de San Agustín de Arequipa, Perú.

## 1. Descripción del proyecto

Este repositorio contiene el código fuente, los diagramas, los registros experimentales y la documentación técnica de un sistema de bajo costo desarrollado para el monitoreo de material particulado fino (PM2.5) en Arequipa, Perú.

El sistema integra un sensor Sensirion SEN66 y un Arduino Mega 2560 para la adquisición de concentraciones de PM2.5, temperatura y humedad relativa. Las mediciones se almacenan en una tarjeta microSD, utilizando un reloj en tiempo real DS3231 para registrar la fecha y hora de cada lectura.

Asimismo, incorpora una pantalla LCD de 20×4 para la visualización local y un módulo Dragino LA66 para la comunicación inalámbrica mediante LoRaWAN hacia la plataforma The Things Network (TTN).

## 2. Componentes del sistema

| Componente | Función |
|---|---|
| Sensirion SEN66 | Medición de PM2.5, temperatura y humedad relativa. |
| Arduino Mega 2560 | Adquisición, procesamiento y control del sistema. |
| Dragino LA66 LoRaWAN Shield | Transmisión inalámbrica de datos. |
| Dragino LPS8N | Puerta de enlace LoRaWAN. |
| RTC DS3231 | Registro de fecha y hora. |
| Módulo microSD | Almacenamiento local de mediciones. |
| LCD 20×4 | Visualización de las variables medidas. |
| Sistema de alimentación | Suministro de energía a los componentes. |
| Carcasa del nodo | Alojamiento de los componentes del prototipo. |

### 2.1. Costo del sistema

| Concepto | Costo (USD) |
|---|---:|
| Nodo de monitoreo SEN66 | 202,91 |
| Gateway Dragino LPS8N | 163,20 |
| **Costo total del sistema** | **366,11** |

El costo del nodo comprende los componentes electrónicos,
el sistema de alimentación y la carcasa del prototipo.

El presupuesto detallado se encuentra disponible en
[Componentes y presupuesto del sistema](docs/componentes.md#6-presupuesto-del-sistema).

## 3. Funcionamiento del sistema

El sistema realiza las siguientes operaciones:

1. Inicialización del Arduino Mega 2560 y de los módulos conectados.
2. Adquisición de PM2.5, temperatura y humedad relativa aproximadamente cada segundo.
3. Verificación de las lecturas y almacenamiento en microSD con fecha y hora.
4. Cálculo de promedios por minuto a partir de las mediciones válidas.
5. Cálculo de promedios de 10 minutos para la comunicación LoRaWAN.
6. Codificación de las variables en paquetes de 11 bytes.
7. Gestión de la transmisión mediante el módulo Dragino LA66.
8. Registro de los eventos de comunicación.
9. Visualización de las mediciones mediante la pantalla LCD.
10. Finalización del monitoreo según el periodo programado,
    independientemente del estado de la comunicación LoRaWAN.

La duración se configura en el programa mediante:

La configuración del firmware disponible se establece mediante:

```cpp
const uint32_t DURACION_MIN = 9UL * 60UL;
const bool INICIO_FIJO = true;
const uint8_t HORA_INICIO = 7, MINUTO_INICIO = 30;
La configuración temporal del firmware disponible se establece mediante:
```cpp
const uint32_t DURACION_MIN = 9UL * 60UL;
const bool INICIO_FIJO = true;
const uint8_t HORA_INICIO = 7, MINUTO_INICIO = 30;

## 4. Evaluación experimental

La evaluación experimental comprendió cinco puntos de monitoreo ubicados en Arequipa, distribuidos en tres etapas.

| Etapa | Punto de monitoreo | Duración | Evaluación |
|---|---|---|---|
| 1 | P1: Óvalo Mariscal Castilla | 8 h | Funcionamiento y almacenamiento. |
| 1 | P2: Av. Independencia | 8 h | Funcionamiento y almacenamiento. |
| 2 | P3: Fundo Maldonado, Socabaya | 24 h | Comparación con el método gravimétrico. |
| 2 | P4: Fundo Santa Marta, Socabaya | 24 h | Comparación con el método gravimétrico. |
| 3 | P5: Av. Ejército | 9 h | Comunicación LoRaWAN y recepción en TTN. |

### 4.1. Funcionamiento y almacenamiento

En los puntos P1 y P2 se analizaron 2880 registros procesados por punto, correspondientes a periodos de 8 horas, con intervalos de 10 segundos.

Las concentraciones promedio de PM2.5 fueron de 37,90 µg/m³ en P1 y 40,02 µg/m³ en P2. Los archivos procesados presentaron una completitud del 100 % durante los periodos analizados.

### 4.2. Comparación con el método gravimétrico

En los puntos P3 y P4 se compararon las concentraciones promedio de 24 horas registradas por el SEN66 con las concentraciones obtenidas mediante el método gravimétrico.

| Punto | SEN66 (µg/m³) | Gravimétrico (µg/m³) | Diferencia (µg/m³) | Error relativo (%) |
|---|---:|---:|---:|---:|
| P3 | 30,38 | 33,36 | -2,98 | 8,94 |
| P4 | 28,09 | 30,94 | -2,85 | 9,20 |

Considerando los dos pares de concentraciones diarias, se obtuvieron los siguientes indicadores:

| Indicador | Resultado (µg/m³) |
|---|---:|
| MBE | -2,91 |
| MAE | 2,91 |
| RMSE | 2,92 |

La disponibilidad de los registros por minuto del SEN66 fue del 100 % en ambos puntos.

Los registros experimentales y los archivos de cálculo se encuentran disponibles en [P3_P4_Comparacion](datos_ejemplo/P3_P4_Comparacion/).


### 4.3. Comunicación LoRaWAN

En el punto P5 se analizaron los registros correspondientes
al 18 de noviembre de 2026, durante un periodo de 9 horas.

| Indicador | Resultado |
|---|---:|
| Ventanas programadas | 54 |
| Transmisiones registradas | 51 |
| Mensajes recibidos según CSV | 51 |
| PDR según registros (%) | 100 |
| Ventanas con recepción (%) | 94,44 |
| RSSI promedio (dBm) | -55,82 |
| SNR promedio (dB) | 9,90 |

Los registros y archivos de cálculo se encuentran disponibles
en [P5_Comunicacion_LoRaWAN](datos_ejemplo/P5_Comunicacion_LoRaWAN/).



## 5. Estructura del repositorio

| Carpeta | Contenido |
|---|---|
| [codigo/](codigo/) | Código Arduino del sistema de monitoreo. |
| [datos_ejemplo/](datos_ejemplo/) | Registros experimentales de los puntos P1–P5. |
| [diagramas/](diagramas/) | Arquitectura, conexiones y flujo de funcionamiento. |
| [docs/](docs/) | Documentación técnica del sistema. |
| [imagenes/](imagenes/) | Fotografías del prototipo y las pruebas. |
| [videos/](videos/) | Material audiovisual de las pruebas del sistema. |


## 6. Código fuente

El código fuente del sistema se encuentra disponible en la carpeta [codigo/](codigo/).

| Archivo | Descripción |
|---|---|
| [Monitoreo_SEN66_LA66_9H.ino](codigo/Monitoreo_SEN66_LA66_9H.ino) | Adquisición, procesamiento, almacenamiento y transmisión de las mediciones del SEN66. |
| [Decoder_TTN.js](codigo/Decoder_TTN.js) | Decodificación de los paquetes LoRaWAN de 11 bytes en The Things Network (TTN). |
| [Procesar_P5.py](codigo/Procesar_P5.py) | Procesamiento de los registros CSV, conciliación de paquetes y cálculo de los indicadores de comunicación. |

El firmware disponible corresponde a una reconstrucción del programa de adquisición, almacenamiento y transmisión, considerando la configuración temporal y la estructura de los datos utilizados en el análisis de P5.

### 6.1. Documentación técnica

- [Instalación y configuración](docs/instalacion.md).
- [Componentes y presupuesto](docs/componentes.md).
- [Funcionamiento del sistema](docs/funcionamiento.md).
- [Conexiones eléctricas](docs/conexiones.md).
- [Comunicación LoRaWAN](docs/lorawan.md).
- [Formato de datos](docs/formato-datos.md).
- [Pruebas experimentales](docs/pruebas.md).

## 7. Archivos de almacenamiento

| Archivo | Descripción |
|---|---|
| PM25SEG.CSV | Registros individuales de las mediciones. |
| PM25MIN.CSV | Promedios por minuto. |
| LORA_TX.CSV | Solicitudes y eventos de transmisión. |
| UART.CSV | Registro de comunicación serial con el LA66. |
| RUN.CSV | Registro de eventos de ejecución. |

Los archivos UART.CSV y RUN.CSV corresponden al firmware disponible y no forman parte de los registros históricos de P5.

Los paquetes LoRaWAN contienen 11 bytes destinados a representar PM2.5, temperatura, humedad relativa, minutos válidos e identificador del paquete.

Los archivos TTN_UPLINKS.CSV y PDR.CSV corresponden a los registros de recepción y al procesamiento de los datos.

## 8. Alcances y restricciones

El sistema permite adquirir, procesar y almacenar mediciones de PM2.5, temperatura y humedad relativa, así como transmitir información mediante LoRaWAN.

La evaluación experimental comprendió periodos de 8 horas en P1 y P2, 24 horas en P3 y P4, y 9 horas en P5.

La comparación gravimétrica se realizó durante una jornada de 24 horas en cada punto, utilizando los registros de control de calidad del laboratorio. Los resultados permiten cuantificar las diferencias entre ambos métodos, pero no establecer una calibración del SEN66. La incertidumbre y la trazabilidad metrológica de las concentraciones gravimétricas requieren confirmación documental.

La evaluación de la comunicación LoRaWAN se realizó mediante la conciliación de los registros disponibles.
El PDR calculado corresponde a los estados registrados en los archivos CSV. La confirmación independiente de
las transmisiones físicas requiere los registros experimentales originales.

## 9. Material audiovisual

El material audiovisual del funcionamiento del nodo, las pruebas de adquisición y almacenamiento de datos y la comunicación LoRaWAN se encuentra organizado en la carpeta [videos/](videos/).

## 10. Autores

**Adailton Javier Aguilar Concha**

**Roberth Quispe Bustamante**

Escuela Profesional de Ingeniería Electrónica  
Universidad Nacional de San Agustín de Arequipa  
Arequipa, Perú.
