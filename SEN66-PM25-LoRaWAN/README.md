# Sistema de monitoreo de PM2.5 basado en SEN66

## Descripción

Este repositorio documenta el desarrollo de un sistema de bajo costo para el monitoreo de material particulado fino (PM2.5) en Arequipa, Perú. El nodo integra un sensor Sensirion SEN66 y un Arduino Mega 2560 para adquirir mediciones de PM2.5, temperatura y humedad relativa.

El programa utilizado como referencia para esta documentación registra las mediciones con fecha y hora proporcionadas por el DS3231, las almacena en una tarjeta microSD y calcula promedios por minuto. También contempla la comunicación LoRaWAN mediante un módulo Dragino LA66 y la recepción de datos en The Things Network (TTN).

> **Estado:** documentación preliminar. El código definitivo, las fotografías, los diagramas validados y los videos de pruebas se incorporarán posteriormente. No se presentan resultados experimentales verificados en este repositorio.

## Componentes principales

| Componente | Función |
|---|---|
| Sensor SEN66 | Medición de PM2.5, temperatura y humedad relativa |
| Arduino Mega 2560 | Adquisición y procesamiento de datos |
| DS3231 | Fecha y hora de los registros |
| Módulo microSD | Almacenamiento local |
| Pantalla LCD 20x4 con interfaz I2C | Visualización de datos y estado |
| Dragino LA66 | Comunicación LoRaWAN |
| Gateway Dragino LPS8N | Recepción de paquetes LoRaWAN, sujeto a configuración y cobertura |

## Funcionamiento resumido

1. El SEN66 calcula internamente la concentración de partículas y proporciona sus resultados mediante I2C.
2. El Arduino consulta el sensor aproximadamente cada segundo y revisa la validez básica de los datos.
3. Se registra una fila por segundo en `PM25SEG.CSV`; si la lectura no es válida, se emplean campos `NA`.
4. Se calculan promedios de PM2.5, temperatura y humedad para cada minuto y se guardan en `PM25MIN.CSV`.
5. La versión de código tomada como referencia intenta transmitir un promedio por minuto mediante el LA66 cuando existe unión a la red y se cumplen sus condiciones de envío. La recepción efectiva debe verificarse en TTN.

**Importante:** la versión revisada todavía **no** empaqueta 15 promedios para enviarlos en un único mensaje cada 15 minutos. La documentación debe actualizarse si cambia el algoritmo definitivo.

## Documentación

- [Componentes](docs/componentes.md)
- [Conexiones e interfaces](docs/conexiones.md)
- [Instalación de software y librerías](docs/instalacion.md)
- [Funcionamiento del programa](docs/funcionamiento.md)
- [Formato de archivos CSV](docs/formato-datos.md)
- [Transmisión LoRaWAN y estructura del mensaje](docs/lorawan.md)
- [Plan de pruebas y evidencias](docs/pruebas.md)

## Archivos del repositorio

| Carpeta | Contenido |
|---|---|
| [`codigo/`](codigo/) | Programa Arduino (por incorporar) |
| [`docs/`](docs/) | Documentación técnica |
| [`diagramas/`](diagramas/) | Esquemas revisados del sistema (por incorporar) |
| [`imagenes/`](imagenes/) | Fotografías del prototipo (por incorporar) |
| [`videos/`](videos/) | Guion y enlaces de videos reales de prueba |
| [`datos_ejemplo/`](datos_ejemplo/) | Encabezados CSV y descripción de campos; sin datos simulados |

## Código fuente

El archivo `.ino` definitivo se añadirá a `codigo/` después de revisar su correspondencia con la metodología y comprobar su funcionamiento. Consulta [las instrucciones](codigo/README.md).

## Resultados y alcance

Se propone evaluar el funcionamiento del nodo, la disponibilidad de registros, la transmisión de datos y las diferencias de medición respecto a un instrumento independiente. Los resultados se publicarán solamente después de realizar las pruebas.

## Videos y material complementario

Pendientes de incorporación. Los enlaces definitivos se añadirán en [`videos/README.md`](videos/README.md), preferentemente a un depósito científico con DOI cuando corresponda.

## Referencia y reutilización

La versión de código y la documentación utilizadas en el artículo deberán identificarse de forma inequívoca. Se añadirá el DOI de Zenodo cuando exista. La licencia se definirá con los autores del proyecto; si el repositorio ya tiene un archivo `LICENSE`, revisar su contenido antes de publicar.
