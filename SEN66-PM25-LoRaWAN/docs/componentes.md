# Componentes del nodo de monitoreo

## Hardware considerado

| Componente | Función en el sistema | Estado documental |
|---|---|---|
| Arduino Mega 2560 | Controlador principal | Identificado en el código |
| Sensirion SEN66 | Medición de PM2.5, temperatura y humedad | Identificado en el código |
| RTC DS3231 | Fecha y hora para los registros | Identificado en el código |
| Tarjeta y módulo microSD | Registro local de datos | Identificado en el código |
| Pantalla LCD 20 x 4 con adaptador I2C | Visualización local | Identificado en el código |
| Dragino LA66 LoRaWAN Shield | Solicitud de transmisión LoRaWAN | Identificado en el código |
| Gateway Dragino LPS8N | Recepción de la red, sujeto a cobertura y configuración | Incorporado al diseño del proyecto |
| Fuente de alimentación regulada | Energía para los módulos | Especificar modelo y características verificadas |

## Variables utilizadas por el programa de referencia

- PM2.5: concentración másica en µg/m³.
- Temperatura: °C.
- Humedad relativa: %.

El SEN66 también ofrece otros resultados, pero el programa de referencia conserva como variables de salida **PM2.5, temperatura y humedad relativa**.

## Datos pendientes de completar

- [ ] Modelo exacto del módulo microSD y tipo de interfaz de nivel lógico.
- [ ] Modelo de LCD/adaptador I2C y dirección confirmada.
- [ ] Modelo y especificaciones de la fuente de alimentación ya validada.
- [ ] Versión de hardware/firmware del LA66.
- [ ] Región y parámetros LoRaWAN compatibles con la instalación autorizada.
- [ ] Modelo del instrumento independiente para la comparación, si finalmente se utiliza.

**Nota:** los modelos de alimentación y los valores eléctricos deben comprobarse en sus fichas técnicas y con personal competente antes de emplearse. Este documento no sustituye la verificación del montaje.
