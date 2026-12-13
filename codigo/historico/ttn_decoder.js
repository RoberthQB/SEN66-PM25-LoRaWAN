
function decodeUplink(input) {
    const bytes = input.bytes;

    if (!bytes || bytes.length !== 7) {
        return {
            errors: [
                "El paquete debe contener 7 bytes."
            ]
        };
    }

    // Lectura de enteros de 16 bits
    // Byte más significativo primero.
    function readUInt16(index) {
        return (bytes[index] << 8) | bytes[index + 1];
    }

    // PM2.5
    const pm25 = readUInt16(0) / 10;

    // Temperatura con signo
    let tempRaw = readUInt16(2);
    if (tempRaw >= 32768) {
        tempRaw -= 65536;
    }
    const temperature = tempRaw / 10;

    // Humedad relativa
    const humidity = readUInt16(4) / 10;

    // Cantidad de minutos válidos (0 a 10)
    const validMinutes = bytes[6];

    return {
        data: {
            pm25_ug_m3: pm25,
            temperature_c: temperature,
            humidity_percent: humidity,
            valid_minutes: validMinutes
        }
    };
}
