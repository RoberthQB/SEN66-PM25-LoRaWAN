# Código fuente

Esta carpeta está preparada para recibir el programa Arduino definitivo.

**Pendiente:** incorporar el archivo `.ino` utilizado en las pruebas del artículo. No se ha incluido ningún código de medición en esta plantilla para no confundir una versión preliminar con la versión final.

## Antes de subir el archivo

1. Verificar que compila para **Arduino Mega 2560** y que las bibliotecas indicadas en [`../docs/instalacion.md`](../docs/instalacion.md) son las utilizadas.
2. Eliminar las claves privadas de activación LoRaWAN y cualquier contraseña o token.
3. Revisar que el archivo y los nombres de salida CSV correspondan con la documentación.
4. Si el programa cambia su intervalo de transmisión, actualizar `README.md`, `docs/funcionamiento.md` y `docs/lorawan.md`.
5. Registrar la versión del programa y la fecha de la prueba en la documentación.

**Sugerencia:** conservar el nombre original del archivo hasta tener una versión estable; entonces identificarla con una etiqueta de versión de GitHub.
