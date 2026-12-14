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

El costo del nodo comprende los componentes electrónicos, el sistema de alimentación y la carcasa del prototipo.

El presupuesto detallado se encuentra disponible en [Componentes y presupuesto del sistema](docs/componentes.md#6-presupuesto-del-sistema).

## 3. Funcionamiento del sistema

El sistema realiza las siguientes operaciones:

1. Inicialización del Arduino Mega 2560 y de los módulos conectados.
2. Adquisición de PM2.5, temperatura y humedad relativa aproximadamente cada segundo.
3. Verificación de las lecturas y almacenamiento en microSD con fecha y hora.
4. Cálculo de promedios por minuto a partir de las mediciones válidas.
5. Cálculo de promedios de diez minutos para la comunicación LoRaWAN.
6. Codificación de las variables en paquetes de 11 bytes.
7. Gestión de la transmisión mediante el módulo Dragino LA66.
8. Registro de los estados e incidencias de comunicación.
9. Visualización de las mediciones mediante la pantalla LCD.
10. Finalización de la adquisición según el periodo programado, independientemente del estado de la comunicación LoRaWAN.

La versión disponible del firmware establece una duración de 900 minutos (15 horas), ventanas de diez minutos e inicio de adquisición al concluir la inicialización. El RTC proporciona las etiquetas temporales y el tiempo de adquisición se controla mediante millis().

## 4. Evaluación experimental

La evaluación experimental comprendió cinco puntos de monitoreo ubicados en Arequipa, distribuidos en tres etapas.

| Etapa | Punto de monitoreo | Duración | Evaluación |
|---|---|---|---|
| 1 | P1: Óvalo Mariscal Castilla | 8 h | Funcionamiento y almacenamiento. |
| 1 | P2: Av. Independencia | 8 h | Funcionamiento y almacenamiento. |
| 2 | P3: Fundo Maldonado, Socabaya | 24 h | Comparación con el método gravimétrico. |
| 2 | P4: Fundo Santa Martha, Socabaya | 24 h | Comparación con el método gravimétrico. |
| 3 | P5: Av. Ejército | 15 h | Comunicación LoRaWAN y recepción en TTN. |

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

En P5 se analizaron los registros del 5 de diciembre de 2026, entre las 06:00 y las 21:00 horas, durante un periodo de 15 horas.

| Indicador | Resultado |
|---|---:|
| Registros individuales | 54000 |
| Registros válidos | 53999 |
| Disponibilidad (%) | 99,9981 |
| Ventanas programadas | 90 |
| Paquetes con TX Done registrado | 90 |
| Mensajes únicos recibidos según CSV | 90 |
| Estados ACK no determinados | 90 |
| PDR según registros (%) | 100 |
| Ventanas con recepción (%) | 100 |
| RSSI promedio (dBm) | -56,93 |
| SNR promedio (dB) | 9,99 |

Los registros y archivos de cálculo se encuentran disponibles en [P5_Comunicacion_LoRaWAN](datos_ejemplo/P5_Comunicacion_LoRaWAN/), incluidos el [Excel de cálculos](datos_ejemplo/P5_Comunicacion_LoRaWAN/Calculos_PDR_P5.xlsx) y los [resultados de Python](datos_ejemplo/P5_Comunicacion_LoRaWAN/resultados_P5/).

## 5. Estructura del repositorio

| Carpeta | Contenido |
|---|---|
| [codigo/](codigo/) | Firmware, decodificador y procesamiento Python. |
| [datos_ejemplo/](datos_ejemplo/) | Registros experimentales de los puntos P1–P5. |
| [diagramas/](diagramas/) | Arquitectura, conexiones y flujo de funcionamiento. |
| [docs/](docs/) | Documentación técnica del sistema. |
| [evidencias/](evidencias/) | Registros fotográficos de alimentación y distribución interna. |
| [imagenes/](imagenes/) | Fotografías del prototipo y las pruebas. |
| [videos/](videos/) | Material audiovisual de las pruebas del sistema. |

## 6. Código fuente

El código fuente del sistema se encuentra disponible en la carpeta [codigo/](codigo/).

| Archivo | Descripción |
|---|---|
| [Monitoreo_SEN66_LA66_15H_10MIN.ino](codigo/Monitoreo_SEN66_LA66_15H_10MIN.ino) | Adquisición, procesamiento, almacenamiento y transmisión de las mediciones del SEN66. |
| [Decoder_TTN.js](codigo/Decoder_TTN.js) | Decodificación de los paquetes LoRaWAN de 11 bytes en TTN. |
| [Procesar_P5.py](codigo/Procesar_P5.py) | Procesamiento de los seis CSV, conciliación y cálculo de indicadores. |

Las versiones anteriores se conservan en [codigo/historico/](codigo/historico/). La correspondencia exacta del firmware publicado con la versión ejecutada durante P5 requiere confirmación documental.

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
| PM25SEG.CSV | Registros individuales de las mediciones y su validez. |
| PM25MIN.CSV | Promedios por minuto y número de muestras válidas. |
| LORA_TX.CSV | Identificadores, estados finales e incidencias de transmisión. |
| UART.CSV | Comandos y respuestas del LA66. |
| RUN.CSV | Eventos de ejecución. |

Los paquetes LoRaWAN contienen 11 bytes destinados a representar PM2.5, temperatura, humedad relativa, minutos válidos e identificador del paquete.

En P5 se dispone de los cinco registros locales y el CSV de recepción TTN_UPLINKS. PDR.csv se genera durante el procesamiento posterior, no en el firmware disponible.

## 8. Alcances y restricciones

El sistema permite adquirir, procesar y almacenar mediciones de PM2.5, temperatura y humedad relativa, así como transmitir información mediante LoRaWAN.

La evaluación experimental comprendió periodos de 8 horas en P1 y P2, 24 horas en P3 y P4, y 15 horas en P5.

La comparación gravimétrica se realizó durante una jornada de 24 horas en cada punto, utilizando los registros de control de calidad del laboratorio. Los resultados permiten cuantificar las diferencias entre ambos métodos, pero no establecer una calibración del SEN66. La incertidumbre y la trazabilidad metrológica de las concentraciones gravimétricas requieren confirmación documental.

Los indicadores corresponden a la conciliación de los archivos CSV disponibles. Los identificadores de los registros de P5 corresponden al inicio de las ventanas; el firmware publicado genera el identificador al cierre. La hora efectiva de transmisión, la procedencia de los eventos originales y la correspondencia exacta del firmware ejecutado requieren confirmación documental independiente.

Los estados ACK no determinados no se interpretan como confirmaciones ni como paquetes perdidos.

La autonomía y el consumo energético del nodo completo no se determinaron experimentalmente.

## 9. Material audiovisual

El material audiovisual del funcionamiento del nodo, las pruebas de adquisición y almacenamiento de datos y la comunicación LoRaWAN se encuentra organizado en [videos/](videos/).

## 10. Autores

**Adailton Javier Aguilar Concha**

**Roberth Quispe Bustamante**

Escuela Profesional de Ingeniería Electrónica  
Universidad Nacional de San Agustín de Arequipa  
Arequipa, Perú.
