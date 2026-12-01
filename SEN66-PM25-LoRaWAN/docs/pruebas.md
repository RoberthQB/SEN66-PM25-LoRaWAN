# Plan de pruebas y registro de evidencias

Este documento es una guía de registro. **No contiene resultados ni declara pruebas realizadas.**

## Pruebas de funcionamiento por verificar

| Elemento | Comprobación | Evidencia sugerida | Estado |
|---|---|---|---|
| SEN66 | Se recuperan PM2.5, T y HR | Registro serial y LCD | Pendiente |
| DS3231 | Fecha y hora correctas | Registro CSV | Pendiente |
| microSD | Se crean `PM25SEG.CSV` y `PM25MIN.CSV` | Copia de encabezados y filas reales | Pendiente |
| Promedio por minuto | Cálculo conforme a muestras válidas | Comparación manual de un minuto | Pendiente |
| Pantalla LCD | Visualiza lecturas y estados | Foto/video | Pendiente |
| LA66 y TTN | Coincidencia entre solicitud y recepción real | Captura de TTN y registro serial | Pendiente |
| Equipo completo | Mantiene operación durante la sesión | Bitácora de funcionamiento | Pendiente |

## Formato de bitácora

| Campo | Completar después de la prueba |
|---|---|
| Fecha | __________________ |
| Lugar | __________________ |
| Hora de inicio y fin | __________________ |
| Versión del `.ino` | __________________ |
| Versión de las bibliotecas | __________________ |
| Fuente de alimentación verificada | __________________ |
| Región/red LoRaWAN verificada | __________________ |
| Fallas o interrupciones observadas | __________________ |
| Nombre de archivos de evidencia | __________________ |

## Ensayos de campo propuestos

El proyecto contempla monitoreo en tres avenidas de Arequipa: Ejército, Aviación e Independencia, durante periodos previstos de 8 h por punto. Las **ubicaciones exactas, fechas, condiciones de instalación y resultados** deben agregarse únicamente después de verificarlos; no inventar coordenadas ni mediciones.

## Evaluación posterior

- Estadística descriptiva de PM2.5.
- Promedios por minuto y por hora dentro de cada sesión.
- Disponibilidad de datos, con criterio de validez explícito.
- Relación entre paquetes realmente transmitidos y paquetes recibidos, con identificadores que permitan evitar duplicados.
- Diferencias respecto a un instrumento independiente, cuando exista una comparación simultánea real.

No usar resultados de una sesión de 8 h para afirmar promedios diarios de 24 h de una ubicación.
