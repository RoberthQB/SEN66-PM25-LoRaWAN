# Preparación del entorno de programación

## Entorno

- Placa prevista: **Arduino Mega 2560**.
- Entorno: **Arduino IDE**.
- Versión del IDE utilizada en la compilación final: **PENDIENTE DE ANOTAR**.
- Versión del núcleo de placa Arduino AVR: **PENDIENTE DE ANOTAR**.

## Bibliotecas identificadas en el programa de referencia

| Encabezado del código | Uso |
|---|---|
| `Wire.h` | I2C |
| `SPI.h` | Bus SPI |
| `SD.h` | Archivos en microSD |
| `SensirionI2cSen66.h` | Comunicación con el SEN66 |
| `LiquidCrystal_I2C.h` | Control de la pantalla LCD |
| `RTClib.h` | Fecha y hora con DS3231 |
| `SoftwareSerial.h` | Interfaz UART por software del LA66 |
| `math.h`, `string.h` | Operaciones auxiliares |

Algunas bibliotecas forman parte del entorno Arduino; otras deben instalarse desde el administrador de bibliotecas o sus repositorios oficiales. En especial, comprobar que la biblioteca instalada incluya `SensirionI2cSen66.h` y los métodos utilizados por el programa.

## Pasos previstos

1. Instalar Arduino IDE y seleccionar **Arduino Mega or Mega 2560**.
2. Instalar las bibliotecas externas compatibles con el archivo `.ino` definitivo.
3. Incorporar el programa cuando esté revisado.
4. Compilar el archivo y corregir las dependencias faltantes.
5. Registrar las versiones exactas de las bibliotecas utilizadas.
6. Realizar las verificaciones de funcionamiento indicadas en [`pruebas.md`](pruebas.md).

## Parámetros visibles en la versión revisada

| Ajuste | Valor en el programa de referencia |
|---|---|
| Monitor serial USB | `115200` baudios |
| Interfaz LA66 por SoftwareSerial | `9600` baudios |
| Dirección SEN66 | `0x6B` |
| Dirección LCD | `0x27` |
| Chip select microSD | D49 |
| Período de consulta previsto | 1000 ms |

**Atención:** verificar estos valores frente al código definitivo. No publicar claves de activación o credenciales reales de TTN en archivos ni capturas del repositorio.
