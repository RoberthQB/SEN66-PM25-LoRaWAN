// Decoder compatible con los CSV recibidos; version original historica no acreditada.
// SEN66-UNSA V3: 11 bytes, FPort 2, big endian.
function decodeUplink(input) {
  const b = input.bytes;
  if (input.fPort !== 2) return {errors: ['FPort esperado: 2']};
  if (!Array.isArray(b) || b.length !== 11 || b.some(x => !Number.isInteger(x) || x < 0 || x > 255)) {
    return {errors: ['Payload invalido: se esperan 11 bytes']};
  }
  const p = b[0]*256+b[1];
  let t = b[2]*256+b[3];
  if (t >= 32768) t -= 65536;
  const h = b[4]*256+b[5];
  const n = b[6];
  const id = b[7]*16777216+b[8]*65536+b[9]*256+b[10];
  if (n < 1 || n > 10) return {errors: ['Minutos validos fuera de 1..10']};
  if (p > 60000 || t < -400 || t > 1250 || h > 1000) return {errors: ['Variables fuera del rango de codificacion']};
  if (id < 946684800 || id > 4102444799 || id % 600 !== 0) return {errors: ['ID de ventana RTC invalido']};
  return {data: {pm25_promedio:p/10, temperatura_promedio:t/10, humedad_promedio:h/10,
    minutos_validos:n, id_paquete:id}};
}
