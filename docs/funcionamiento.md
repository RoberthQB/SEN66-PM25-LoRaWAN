
# Funcionamiento del sistema de monitoreo SEN66

## 1. Descripción general

El sistema de monitoreo utiliza el sensor Sensirion SEN66 y el Arduino Mega 2560 para adquirir, procesar, almacenar y transmitir mediciones de PM2.5, temperatura y humedad relativa.

El programa disponible se encuentra en [Monitoreo_SEN66_LA66_9H.ino](../codigo/Monitoreo_SEN66_LA66_9H.ino).

## 2. Inicialización del sistema

Al iniciar, el programa configura las interfaces de comunicación y verifica el funcionamiento del reloj DS3231, la tarjeta microSD y el sensor SEN66.

Asimismo, inicializa la pantalla LCD y la comunicación UART con el módulo Dragino LA66.

El inicio de la adquisición se sincroniza mediante el reloj DS3231.

## 3. Configuración temporal

| Parámetro | Configuración |
|---|---|
| Duración | 9 horas |
| Hora de inicio | 07:30 |
| Hora de finalización | 16:30 |
| Intervalo de adquisición programado | 1 s |
| Promedio local | 1 min |
| Ventana de transmisión | 10 min |
| Ventanas programadas | 54 |
| Referencia temporal | Hora local de Perú (UTC-5) |

## 4. Adquisición y almacenamiento

El Arduino comprueba la disponibilidad de una nueva medición del SEN66 en cada segundo programado.

Las lecturas se verifican considerando el estado de comunicación con el sensor y los rangos de las variables.

Los registros válidos, inválidos y omitidos se almacenan en PM25SEG.CSV, junto con la fecha y hora correspondiente.

Al finalizar cada minuto, se calculan los promedios de PM2.5, temperatura y humedad relativa utilizando las muestras válidas disponibles.

Los resultados se almacenan en PM25MIN.CSV.

## 5. Procesamiento de diez minutos

El programa acumula las muestras válidas correspondientes a ventanas completas de diez minutos.

El promedio se determina considerando el número total de muestras válidas acumuladas durante cada ventana.

C10 = Σ(nj × Cj) / Σnj

Donde:

- C10: concentración promedio de diez minutos.
- Cj: concentración promedio del minuto j.
- nj: número de muestras válidas del minuto j.

El mismo procedimiento se aplica a la temperatura y la humedad relativa.

El firmware realiza este cálculo directamente a partir de las sumas acumuladas, evitando el redondeo intermedio de los promedios por minuto.

Si no existen muestras válidas, se registra la ventana sin solicitar una transmisión.

## 6. Preparación del paquete

Los datos se codifican mediante un payload de 11 bytes.

| Campo | Tamaño |
|---|---:|
| PM2.5 promedio | 2 bytes |
| Temperatura promedio | 2 bytes |
| Humedad relativa promedio | 2 bytes |
| Minutos válidos | 1 byte |
| Identificador del paquete | 4 bytes |
| Total | 11 bytes |

El identificador se obtiene a partir de la marca temporal correspondiente al cierre de la ventana de diez minutos.

## 7. Comunicación LoRaWAN

El Arduino solicita la transmisión de los paquetes mediante comandos AT enviados al módulo Dragino LA66.

El programa registra las solicitudes, respuestas, estados de transmisión e incidencias de comunicación.

El firmware dispone de un parámetro para seleccionar el tipo de transmisión. Su configuración predeterminada utiliza mensajes no confirmados.

## 8. Archivos de almacenamiento

| Archivo | Contenido |
|---|---|
| PM25SEG.CSV | Registros individuales. |
| PM25MIN.CSV | Promedios por minuto. |
| LORA_TX.CSV | Eventos asociados a cada paquete. |
| UART.CSV | Comandos y respuestas del LA66. |
| RUN.CSV | Eventos de ejecución del programa. |

## 9. Visualización local

La pantalla LCD de 20×4 presenta las mediciones disponibles de PM2.5, temperatura y humedad relativa, así como el estado del almacenamiento y la comunicación.

## 10. Finalización del monitoreo

La adquisición finaliza cuando se completa el periodo programado, independientemente del estado de la comunicación LoRaWAN.

El programa dispone de un tiempo máximo de 90 segundos para gestionar los paquetes pendientes durante el cierre.

Los eventos de finalización se almacenan en RUN.CSV.

## 11. Diagrama de flujo

![Diagrama de flujo](../diagramas/Diagrama_Flujo_SEN66.png)

El diagrama representa la secuencia funcional del firmware disponible.

## 12. Alcance del firmware

El programa corresponde a una reconstrucción del firmware considerando la configuración temporal y la estructura de datos utilizada en P5.

Su correspondencia exacta con el programa empleado durante la jornada original no ha sido establecida.

