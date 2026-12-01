# Comunicación LoRaWAN y formato del mensaje

Documentación correspondiente al archivo Arduino de referencia. **La solicitud de envío desde el módulo no equivale a recepción confirmada en TTN.**

## Elementos

- Nodo de monitoreo con Arduino Mega 2560.
- Módulo Dragino LA66 por UART con comandos AT.
- Gateway Dragino LPS8N.
- Plataforma The Things Network (TTN).

La compatibilidad entre la región configurada en el módulo, el plan de frecuencias de TTN y el gateway deberá verificarse antes de realizar las pruebas. El código de referencia incluye comandos orientados a una configuración AU915/FSB2; no debe asumirse que esa configuración funciona sin validación de la instalación.

## Datos transmitidos en el código de referencia

El programa construye un mensaje de **7 bytes**, enviado en el puerto de aplicación **FPort 2** cuando se cumplen las condiciones programadas.

| Bytes | Magnitud | Tipo | Escala |
|---|---|---|---|
| 0-1 | PM2.5 | Entero sin signo de 16 bits, orden mayor primero | concentración × 10 |
| 2-3 | Temperatura | Entero con signo de 16 bits, orden mayor primero | temperatura × 10 |
| 4-5 | Humedad relativa | Entero sin signo de 16 bits, orden mayor primero | humedad × 10 |
| 6 | `N_validas` | Entero sin signo de 8 bits | número de muestras válidas |

El paquete **no incluye fecha/hora del RTC**. TTN puede registrar una marca temporal de recepción, pero no debe confundirse automáticamente con el instante exacto de adquisición de cada muestra.

El archivo opcional [`ttn_decoder.js`](ttn_decoder.js) contiene un decodificador del formato anterior para configurarlo como *payload formatter* en TTN. **Solo funcionará si el formato definitivo de 7 bytes no cambia.**

## Intervalo de transmisión

El código revisado intenta enviar promedios por minuto si el LA66 está unido y se cumplen otras condiciones. Se guarda **un único promedio pendiente**, que puede ser sustituido por otro posterior si no se transmitió oportunamente.

**Pendiente de decisión:** si la metodología definitiva requiere enviar un mensaje cada 15 minutos, actualizar firmware, estructura de datos, documentación y comprobación del tamaño de payload. No declarar implementada esa modalidad antes de probarla.

## Información experimental que debe registrarse

| Información | Estado |
|---|---|
| Fecha de la prueba de envío | Pendiente |
| Configuración regional verificada | Pendiente |
| Confirmación de unión (*join*) | Pendiente |
| Paquetes efectivamente solicitados al módulo | Pendiente |
| Paquetes efectivamente recibidos en TTN | Pendiente |
| Captura de pantalla sin credenciales privadas | Pendiente |
