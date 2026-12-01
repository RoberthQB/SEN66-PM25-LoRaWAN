# Funcionamiento del programa Arduino

## Funcionamiento del sistema de monitoreo

El sistema utiliza un sensor SEN66 para adquirir mediciones de concentración de PM2.5, temperatura y humedad relativa. La comunicación con el Arduino Mega 2560 se realiza mediante el protocolo I2C.

El SEN66 procesa internamente las señales ópticas y proporciona los valores de concentración de partículas. El Arduino obtiene estas mediciones mediante la biblioteca Sensirion I2C SEN66 y verifica su validez antes de utilizarlas.

El programa de referencia realiza lecturas aproximadamente cada segundo y registra las mediciones en una tarjeta microSD, utilizando la fecha y hora proporcionadas por el DS3231.

Asimismo, calcula promedios por minuto de PM2.5, temperatura y humedad relativa. Los registros individuales y los promedios se almacenan en archivos CSV independientes.

La comunicación inalámbrica se realiza mediante el módulo Dragino LA66, que permite solicitar la transmisión de información por LoRaWAN hacia la plataforma The Things Network (TTN), a través de una puerta de enlace compatible.

La recepción efectiva de los paquetes debe verificarse en TTN durante las pruebas de funcionamiento.

## 1. Inicio

El programa inicializa el bus I2C, la LCD, el RTC DS3231, la microSD, el SEN66 y la interfaz serie del LA66. Muestra el estado de los módulos por el monitor serial y la LCD.

## 2. Adquisición

Se programa una lectura aproximadamente cada 1000 ms. La fecha y hora se obtienen del DS3231. Se evita procesar dos muestras con el mismo segundo del RTC.

La biblioteca `SensirionI2cSen66.h` recupera PM2.5, temperatura y humedad. El Arduino no ejecuta una calibración óptica; los valores de PM2.5 ya proceden del procesamiento interno del SEN66.

El programa aplica comprobaciones básicas de rango y de valor numérico finito para marcar las lecturas válidas. **No se ha implementado un ajuste experimental de PM2.5 por humedad o por comparación con otro instrumento**.

## 3. Registro por segundo

Si el RTC y la microSD están disponibles, se escribe una fila en `PM25SEG.CSV`. Si una lectura no supera las verificaciones básicas, se registra como `NA` con el indicador de validez en cero.

## 4. Promedios por minuto

Al cambiar el minuto del RTC se promedian las muestras válidas del intervalo. Se almacena el resultado y su número de muestras válidas en `PM25MIN.CSV`. Cuando no existen muestras válidas, se documenta el minuto con valores `NA`.

El valor `MIN_VALIDAS_PARA_ENVIO` está establecido en `1` en el archivo de referencia. **No es un umbral metodológico validado de calidad**; debe revisarse antes de la evaluación definitiva.

## 5. Comunicación LoRaWAN

La versión de referencia mantiene **un solo promedio pendiente**, intenta comprobar la unión del LA66 con la red y solicita su envío cuando corresponde. Si un promedio nuevo sustituye a uno pendiente, puede perderse el anterior en la cola de transmisión. Por tanto, **no puede afirmarse que se transmiten todos los promedios ni que TTN los recibe todos**.

Tampoco implementa un paquete que contenga 15 promedios de un minuto cada 15 minutos. Si ese es el diseño final seleccionado, se deberá actualizar el código y esta documentación.

## 6. Visualización

La LCD alterna pantallas de valores medidos, fecha/hora y datos de presentación del proyecto. Los estados presentados deben interpretarse con las verificaciones adicionales del monitor serial y TTN.

## 7. Limitaciones conocidas por documentación

- Aún no se dispone aquí de resultados de validación experimental.
- Las transmisiones y su recepción efectiva deben contrastarse con los registros de TTN.
- Las condiciones de alimentación, configuración regional y cobertura deben verificarse en el montaje final.
- El intervalo operativo puede variar por retardos de procesamiento o comunicación; no se deben fabricar registros para cubrir muestras ausentes.
