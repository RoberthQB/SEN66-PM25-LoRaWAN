
# Funcionamiento del sistema de monitoreo SEN66

## 1. Descripción general

El sistema utiliza el sensor Sensirion SEN66 y el Arduino Mega 2560 para adquirir, procesar, almacenar y transmitir mediciones de PM2.5, temperatura y humedad relativa.

El programa disponible se encuentra en [Monitoreo_SEN66_LA66_15H_10MIN.ino](../codigo/Monitoreo_SEN66_LA66_15H_10MIN.ino).

## 2. Inicialización del sistema

El programa inicializa las interfaces y módulos, verifica el reloj DS3231, la tarjeta microSD y el sensor SEN66, e inicializa la pantalla LCD y la comunicación UART.

La adquisición comienza al finalizar la inicialización cuando se cumplen las condiciones previstas por el programa. El RTC proporciona las etiquetas temporales; millis() controla los intervalos y la duración.

## 3. Configuración temporal

| Parámetro | Configuración |
|---|---|
| Duración nominal | 15 horas (900 min) |
| Inicio | Al finalizar la inicialización |
| Finalización | Al completar la duración programada |
| Intervalo de adquisición programado | 1 s |
| Promedio local | 1 min |
| Ventana de transmisión | 10 min |
| Ventanas nominales | 90 |
| Referencia temporal de P5 | Hora local de Perú (UTC-5) |

El horario 06:00–21:00 corresponde a los registros analizados de P5, no a una hora fija programada en el firmware.

## 4. Adquisición y almacenamiento

El Arduino intenta adquirir las mediciones aproximadamente cada segundo. Las lecturas se verifican considerando la respuesta del sensor, valores finitos y rangos de las variables.

PM25SEG.CSV almacena los registros con su indicador de validez. Los promedios por minuto se calculan a partir de las muestras válidas disponibles y se almacenan en PM25MIN.CSV.

La versión disponible no realiza una consulta explícita de disponibilidad de una nueva lectura mediante getDataReady ni genera filas de relleno para todos los segundos omitidos. Por tanto, el intervalo nominal no garantiza por sí mismo la frescura ni la completitud de las mediciones.

## 5. Procesamiento de diez minutos

El programa acumula las muestras válidas correspondientes a cada ventana completa.

El promedio ponderado puede expresarse como:

C10 = Σ(nj × Cj) / Σnj

Donde:

- C10: concentración promedio de diez minutos.
- Cj: concentración promedio del minuto j.
- nj: número de muestras válidas del minuto j.

El mismo procedimiento se aplica a temperatura y humedad relativa.

El firmware calcula directamente los promedios a partir de las sumas acumuladas de las lecturas, sin redondear previamente los promedios por minuto.

Si una ventana no contiene muestras válidas, registra el estado NO_ENVIADO.

## 6. Preparación del paquete

| Bytes | Variable | Codificación |
|---|---|---|
| 1–2 | PM2.5 promedio | Entero de 16 bits sin signo, escala ×10 |
| 3–4 | Temperatura promedio | Entero de 16 bits con signo, escala ×10 |
| 5–6 | Humedad relativa promedio | Entero de 16 bits sin signo, escala ×10 |
| 7 | Minutos válidos | Entero de 8 bits sin signo |
| 8–11 | ID del paquete | Entero de 32 bits sin signo |
| **Total** | | **11 bytes** |

El identificador se obtiene a partir de la marca temporal del RTC al cierre de la ventana en el firmware disponible. Los CSV de P5 utilizan etiquetas de inicio de ventana.

## 7. Comunicación LoRaWAN

El Arduino solicita el envío de los paquetes mediante el módulo Dragino LA66. La versión publicada utiliza solicitudes confirmadas.

El programa distingue la aceptación del comando, el evento TX Done y la respuesta de confirmación.

Los comandos y respuestas se registran en UART.CSV y el estado final de cada paquete en LORA_TX.CSV. Los envíos rechazados, no enviados o reemplazados se conservan como estados diferenciados.

## 8. Archivos de almacenamiento

| Archivo | Descripción |
|---|---|
| PM25SEG.CSV | Registros individuales de las mediciones y su validez. |
| PM25MIN.CSV | Promedios por minuto y número de muestras válidas. |
| LORA_TX.CSV | Identificadores, estados finales e incidencias de transmisión. |
| UART.CSV | Comandos y respuestas del LA66. |
| RUN.CSV | Eventos de ejecución. |

## 9. Visualización local

La pantalla LCD de 20×4 presenta las mediciones disponibles y los estados de funcionamiento del sistema.

## 10. Finalización del monitoreo

El tiempo de adquisición se controla mediante millis(), independientemente de la recepción de mensajes LoRaWAN.

Al completar los 900 minutos, el programa finaliza la adquisición, cierra el promedio local pendiente y contempla un periodo de hasta 90 segundos para gestionar las transmisiones pendientes.

El evento FIN se registra en RUN.CSV.

## 11. Diagrama de flujo

![Diagrama de flujo](../diagramas/Diagrama%20de%20flujo.png)

El diagrama documenta la arquitectura funcional del sistema. Para los detalles temporales y los estados de comunicación de la versión actual se utiliza el código fuente publicado.

## 12. Alcance del firmware

Los indicadores corresponden a la conciliación de los archivos CSV disponibles. Los identificadores de los registros de P5 corresponden al inicio de las ventanas; el firmware publicado genera el identificador al cierre.

La hora efectiva de transmisión, la procedencia de los eventos originales y la correspondencia exacta del firmware ejecutado requieren confirmación documental independiente.

La compilación, las pruebas de duración y el comportamiento físico del nodo requieren verificación experimental.

Los resultados de consistencia de P5 se encuentran en [resultados_P5](../datos_ejemplo/P5_Comunicacion_LoRaWAN/resultados_P5/).
