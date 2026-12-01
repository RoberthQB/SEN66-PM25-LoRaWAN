/*
 * Decodificador OPCIONAL para TTN (The Things Stack).
 * Adaptado al formato del archivo Arduino de referencia:
 * PM2.5 x10 (u16), temperatura x10 (i16), humedad x10 (u16), N (u8).
 * Orden de bytes: big-endian. FPort previsto: 2.
 * Este archivo NO prueba que los datos hayan llegado a TTN.
 * Si cambia el formato de payload del programa, actualizar este decodificador.
 */
function decodeUplink(input) {
  var b = input.bytes;
  if (!b || b.length !== 7) {
    return { errors: ["Se esperaba un mensaje de 7 bytes"] };
  }
  var pm10 = (b[0] << 8) | b[1];
  var temp10 = (b[2] << 8) | b[3];
  if (temp10 & 0x8000) temp10 -= 0x10000;
  var hr10 = (b[4] << 8) | b[5];
  return {
    data: {
      pm25_ug_m3: pm10 / 10,
      temperatura_C: temp10 / 10,
      humedad_pct: hr10 / 10,
      n_validas: b[6]
    }
  };
}
