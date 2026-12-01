# Interfaces y conexiones documentadas

Las asignaciones siguientes se extrajeron del programa Arduino de referencia. **No equivalen a una validación física del cableado.** Deben cotejarse con el montaje final, las versiones de los módulos y sus hojas de datos.

## I2C (Arduino Mega 2560)

| Dispositivo | Interfaz | Dirección configurada o habitual |
|---|---|---|
| SEN66 | SDA, SCL | `0x6B` |
| DS3231 | SDA, SCL | `0x68` (habitual) |
| Pantalla LCD 20x4 con adaptador I2C | SDA, SCL | `0x27` en el código |

En Arduino Mega 2560 se usan **SDA: D20** y **SCL: D21**. Los tres dispositivos pueden compartir el bus por tener direcciones diferentes.

## microSD: SPI

| Señal | Arduino Mega 2560 |
|---|---|
| MOSI | D51 |
| MISO | D50 |
| SCK | D52 |
| CS definido en el código | D49 |

El programa pone D53 como salida para conservar el modo maestro SPI. La asignación real depende del módulo y de los demás dispositivos conectados al bus.

## Dragino LA66: comunicación serie

El código de referencia declara `SoftwareSerial LA66(10, 11)`; en esa llamada, el primer número es **RX del Mega (D10)** y el segundo **TX del Mega (D11)**. Verificar la correspondencia física y los puentes del Shield antes de dar el esquema por válido.

## Condiciones que deben confirmarse

- La alimentación del SEN66 es de 3,3 V según el fabricante; verificar el módulo específico y sus niveles lógicos.
- Los dispositivos que comparten SDA/SCL deben tener niveles y resistencias de polarización compatibles; no dar por válida una conexión solo por compartir nombre de señales.
- Comprobar la orientación de cada conector con la documentación del fabricante.
- No publicar esquemas con líneas cruzadas ambiguas, terminales sin identificar ni pines inventados.
- Verificar tensiones y protecciones del sistema de alimentación con supervisión técnica antes de energizar el prototipo.

## Archivo gráfico por incorporar

`diagramas/conexiones.png` — esquema definitivo revisado contra el montaje real.
