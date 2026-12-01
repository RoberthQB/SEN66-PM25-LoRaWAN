# Lista de comprobación antes de publicar el repositorio

Este archivo es de trabajo. Márcalo cuando las evidencias existan realmente.

## Etapa A. Preparación de documentación

- [ ] Revisar que el texto del `README.md` corresponda al **código final**.
- [ ] Confirmar el nombre exacto del archivo `.ino` y su versión.
- [ ] Completar las versiones de Arduino IDE y bibliotecas en `docs/instalacion.md`.
- [ ] Revisar las conexiones con el montaje real y el código.
- [ ] Insertar un diagrama de arquitectura y un esquema de conexiones **verificados**.
- [ ] Tomar fotografías reales del prototipo terminado.
- [ ] Confirmar el intervalo de lectura, registro y transmisión. Si se cambia a envío cada 15 minutos, actualizar toda la documentación.

## Etapa B. Seguridad y calidad

- [ ] Revisar que el archivo `.ino` no incluya AppKey, claves privadas, contraseñas ni tokens.
- [ ] Revisar fotos, capturas y videos: no deben mostrar credenciales ni datos personales innecesarios.
- [ ] Compilar el programa en el IDE y anotar la versión de las librerías.
- [ ] Comprobar la fecha/hora del DS3231.
- [ ] Verificar que los CSV reales tengan los encabezados documentados.
- [ ] Documentar qué ocurre ante lecturas inválidas, pérdida de microSD y fallas de conexión.
- [ ] Verificar en TTN si los paquetes enviados realmente llegan; no confundir la solicitud de envío con la recepción.

## Etapa C. Evidencia experimental

- [ ] Grabar una demostración real de lectura del SEN66 y visualización en LCD.
- [ ] Grabar o documentar el almacenamiento y lectura del archivo CSV.
- [ ] Grabar la recepción de un paquete real en TTN, si se confirma.
- [ ] Registrar fecha, lugar, duración y condiciones de cada prueba.
- [ ] Si se publica una comparación con otro instrumento, identificar su modelo y el procedimiento.
- [ ] Diferenciar datos medidos, datos de ejemplo y material todavía no realizado.

## Etapa D. Publicación

- [ ] Subir los archivos de documentación al repositorio de GitHub.
- [ ] Subir el código `.ino` definitivo sin secretos.
- [ ] Comprobar que todos los enlaces del README funcionen.
- [ ] Definir licencia con los coautores (por ejemplo MIT, solo si están de acuerdo).
- [ ] Crear una versión o *release* cuando las pruebas estén terminadas.
- [ ] Archivar una copia de la versión citada en Zenodo, si se decide utilizar DOI.
- [ ] Reemplazar en el artículo los enlaces de ejemplo por los definitivos.
