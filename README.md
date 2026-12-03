# Sistema de monitoreo de PM2.5 basado en el sensor SEN66

**Proyecto:** Desarrollo y evaluación de un sistema de bajo costo para la medición de PM2.5 basado en el sensor SEN66

**Autores:** Adailton Javier Aguilar Concha y Roberth Quispe Bustamante

**Institución:** Universidad Nacional de San Agustín de Arequipa, Perú.

## 1. Descripción del proyecto

Este repositorio contiene el código fuente, los diagramas, la documentación técnica y los registros disponibles del sistema de monitoreo de material particulado fino (PM2.5), desarrollado para su evaluación en Arequipa, Perú.

El sistema integra un sensor Sensirion SEN66 y un Arduino Mega 2560 para adquirir mediciones de PM2.5, temperatura y humedad relativa. Los datos se almacenan en una tarjeta microSD, utilizando un reloj DS3231 para registrar la fecha y hora de cada medición.

Asimismo, incorpora una pantalla LCD de 20×4 para la visualización local y un módulo Dragino LA66 para solicitar transmisiones mediante LoRaWAN hacia la plataforma The Things Network (TTN).

## 2. Componentes principales

- Sensor Sensirion SEN66.
- Arduino Mega 2560.
- Módulo Dragino LA66 LoRaWAN Shield.
- Gateway Dragino LPS8N.
- Reloj en tiempo real DS3231.
- Módulo y tarjeta microSD.
- Pantalla LCD 20×4 con interfaz I2C.
- Sistema de alimentación y componentes auxiliares.

## 3. Funcionamiento del sistema

El programa realiza las siguientes operaciones:

1. Inicializa los componentes del sistema y comprueba su disponibilidad.
2. Adquiere las mediciones del SEN66 aproximadamente cada segundo.
3. Almacena las lecturas con fecha y hora en la tarjeta microSD.
4. Calcula promedios por minuto a partir de las lecturas válidas.
5. Prepara promedios de 10 minutos para su transmisión mediante LoRaWAN.
6. Registra las respuestas de confirmación del módulo LA66.
7. Muestra las mediciones disponibles en la pantalla LCD.

El firmware disponible incorpora una duración de monitoreo configurable. Esta modificación requiere verificación experimental con el hardware.

## 4. Evaluación experimental

La evaluación se organizó en cinco puntos de monitoreo de Arequipa, distribuidos en tres etapas.

| Etapa | Puntos | Duración | Evaluación |
|---|---|---|---|
| Funcionamiento | P1: Óvalo Mariscal Castilla y P2: Av. Independencia | 8 h por punto | Adquisición y almacenamiento de datos. |
| Comparación | P3: Fundo Maldonado y P4: Fundo Santa Martha | 14 h por punto | Comparación SEN66 con registros procesados TISCH. |
| Comunicación | P5: Av. Ejército | 9 h | Comunicación LoRaWAN y recepción de mensajes en TTN. |

En P1 y P2 se analizaron 2880 registros procesados por punto, con concentraciones promedio de 37,90 y 40,02 µg/m³, respectivamente.

En P3 y P4 se calcularon indicadores MBE, MAE y RMSE a partir de las diferencias entre los registros del SEN66 y los valores procesados disponibles del equipo TISCH.

En P5 se identificaron 54 mensajes registrados en TTN, con un PDR preliminar de 98,18 %, calculado bajo el supuesto de 55 transmisiones.

## 5. Contenido del repositorio

| Carpeta | Contenido |
|---|---|
| [codigo](codigo/) | Código fuente Arduino y explicación de su funcionamiento. |
| [datos_ejemplo](datos_ejemplo/) | Archivos CSV y registros de las pruebas P1–P5. |
| [diagramas](diagramas/) | Arquitectura del sistema, conexiones y diagrama de flujo. |
| [docs](docs/) | Documentación técnica, instalación, funcionamiento y LoRaWAN. |
| [imagenes](imagenes/) | Fotografías del prototipo y los puntos de monitoreo. |
| [videos](videos/) | Información y enlaces del material audiovisual del proyecto. |

## 6. Código fuente

El programa principal se encuentra disponible en:

[Monitoreo_SEN66_LA66_PDR.ino](codigo/Monitoreo_SEN66_LA66_PDR.ino)

El firmware fue desarrollado para Arduino Mega 2560 y permite configurar la duración del monitoreo mediante la siguiente constante:

`const unsigned long DURACION_HORAS = 8UL;`

El valor puede modificarse según la duración requerida para cada prueba.

Para conocer las bibliotecas necesarias, las conexiones y el procedimiento de instalación, consultar la [documentación técnica](docs/instalacion.md).

## 7. Archivos generados

Durante el funcionamiento, el programa utiliza tres archivos CSV:

| Archivo | Descripción |
|---|---|
| `PM25SEG.CSV` | Lecturas individuales con fecha, hora y estado de validez. |
| `PM25MIN.CSV` | Promedios por minuto y cantidad de muestras válidas. |
| `PDR.CSV` | Registros de los envíos aceptados y resultados de confirmación ACK. |

Los registros de confirmación ACK no equivalen necesariamente a la tasa de mensajes recibidos en TTN.

## 8. Alcances y restricciones

Los periodos de monitoreo analizados fueron inferiores a 24 horas, por lo que no permiten determinar el cumplimiento del ECA peruano para PM2.5 correspondiente a ese periodo de promedio.

Asimismo, debido a las limitaciones presupuestarias para contratar el servicio completo de medición gravimétrica, la comparación con el equipo TISCH se realizó utilizando registros procesados disponibles. Por ello, los resultados no constituyen una validación gravimétrica independiente del SEN66.

En cuanto a LoRaWAN, el PDR calculado es preliminar y requiere verificar el número de transmisiones efectivamente realizadas y su correspondencia con los registros de TTN.

## 9. Documentación audiovisual

Los videos de funcionamiento del nodo, almacenamiento de datos y comunicación LoRaWAN se documentan en la carpeta [videos](videos/).

Los enlaces a Google Drive deben incorporarse cuando se haya confirmado el acceso público al material.

## 10. Licencia

Este repositorio incluye un archivo [LICENSE](LICENSE) con la licencia MIT.
