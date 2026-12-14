# Documentación técnica del sistema SEN66–LoRaWAN

## Descripción

Esta carpeta contiene la documentación técnica del sistema de monitoreo de material particulado fino (PM2.5), desarrollado con el sensor SEN66, Arduino Mega 2560 y comunicación LoRaWAN mediante el módulo Dragino LA66.

Los documentos describen los componentes utilizados, las conexiones, la estructura de los registros, el funcionamiento del programa y las pruebas consideradas en el proyecto.

## Documentos disponibles

| Documento | Descripción |
|---|---|
| [Componentes](componentes.md) | Características, funciones y presupuesto del sistema de monitoreo. |
| [Conexiones](conexiones.md) | Interfaces y conexiones entre el Arduino Mega 2560 y los módulos. |
| [Formato de datos](formato-datos.md) | Estructura de los archivos CSV y del paquete LoRaWAN. |
| [Funcionamiento](funcionamiento.md) | Secuencia de adquisición, procesamiento, almacenamiento y transmisión. |
| [Instalación](instalacion.md) | Preparación del entorno Arduino y comprobación inicial. |
| [LoRaWAN](lorawan.md) | Comunicación entre el nodo LA66, el gateway y TTN. |
| [Pruebas](pruebas.md) | Descripción de las evaluaciones realizadas en P1–P5. |
| [Decodificador TTN](../codigo/Decoder_TTN.js) | Decodificación de los paquetes LoRaWAN de 11 bytes. |

## Documentación complementaria

- [Código fuente del sistema](../codigo/)
- [Datos de las pruebas](../datos_ejemplo/)
- [Diagramas del sistema](../diagramas/)
- [Registro fotográfico](../imagenes/)
- [Videos del proyecto](../videos/)

## Proyecto

**Desarrollo y evaluación de un sistema de bajo costo para el monitoreo de PM2.5 basado en el sensor SEN66 con comunicación LoRaWAN.**

Escuela Profesional de Ingeniería Electrónica  
Universidad Nacional de San Agustín de Arequipa  
Arequipa, Perú.
