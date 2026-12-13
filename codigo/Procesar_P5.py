"""P5 - Avenida Ejercito, 05/12/2026. Python 3, sin dependencias externas.
Procesamiento de registros CSV y conciliacion de paquetes LoRaWAN.
"""
import argparse
import base64
import csv
import hashlib
import re
import statistics as st
import struct
from collections import defaultdict, Counter
from datetime import datetime, timedelta, timezone
from decimal import Decimal, ROUND_HALF_UP
from pathlib import Path

INICIO = datetime(2026, 12, 5, 6)
FIN = INICIO + timedelta(hours=15)
N_SEG = int((FIN-INICIO).total_seconds())
N_MIN = N_SEG // 60
N_VENT = N_MIN // 10
ARCHIVOS = {
    'seg': 'PM25SEG_2026-12-05_AV_EJERCITO.csv',
    'min': 'PM25MIN_2026-12-05_AV_EJERCITO.csv',
    'tx': 'LORA_TX_2026-12-05_AV_EJERCITO.csv',
    'rx': 'TTN_UPLINKS_AV_EJERCITO_2026-12-05.csv',
    'uart': 'UART_2026-12-05_AV_EJERCITO.csv',
    'run': 'RUN_2026-12-05_AV_EJERCITO.csv',
}
SEG = ('PM2.5_ug_m3', 'Temperatura_C', 'Humedad_pct')
MIN = ('PM2.5_prom_ug_m3', 'Temperatura_prom_C', 'Humedad_prom_pct')
TAGS = ('PM', 'T', 'HR')


def leer(p, tipo):
    raw = p.read_bytes()
    try:
        texto = raw.decode('utf-8-sig')
    except UnicodeDecodeError:
        texto = raw.decode('cp1252')
    filas = csv.reader(texto.splitlines())
    cab = next(filas)
    if tipo == 'run':
        cab[-1] = cab[-1].rstrip(';')
    salida = []
    reparadas = 0
    for i, fila in enumerate(filas, 2):
        if not any(fila):
            continue
        if tipo == 'uart' and len(fila) == 1:
            fila = next(csv.reader([fila[0]]))
            reparadas += 1
        if len(fila) != len(cab):
            raise ValueError(f'{p.name}: fila {i}, columnas incorrectas')
        salida.append(dict(zip(cab, (v.strip() for v in fila))))
    return salida, reparadas


def fecha(r, campo='Hora'):
    f = r['Fecha']
    d = datetime.strptime(f, '%Y-%m-%d' if '-' in f else '%d/%m/%Y').date()
    return datetime.combine(d, datetime.strptime(r[campo], '%H:%M:%S' if len(r[campo]) == 8 else '%H:%M').time())


def id_rtc(t):
    # Convencion numerica de los CSV: fecha local del RTC sin conversion a UTC.
    return int(t.replace(tzinfo=timezone.utc).timestamp())


def decimal(v):
    try:
        d = Decimal(str(v))
        return d if d.is_finite() else None
    except (ValueError, ArithmeticError):
        return None


def entero(v):
    d = decimal(v)
    return int(d) if d is not None and d == int(d) else None


def redondear(x, n):
    return x.quantize(Decimal(1).scaleb(-n), rounding=ROUND_HALF_UP) if x is not None else None


def grupo(filas, clave):
    g = defaultdict(list)
    for r in filas:
        g[clave(r)].append(r)
    return g


def unico(g, k):
    return g[k][0] if len(g.get(k, [])) == 1 else {}


def escribir(p, filas):
    if not filas:
        p.write_text('', encoding='utf-8')
        return
    campos = list(dict.fromkeys(k for r in filas for k in r))
    with p.open('w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, fieldnames=campos)
        w.writeheader()
        w.writerows(filas)


def resumen(v, a):
    return {'Variable': v, 'N': len(a), 'Media': st.mean(a) if a else None,
            'Min': min(a) if a else None, 'Max': max(a) if a else None,
            'DE_muestral': st.stdev(a) if len(a) > 1 else None}


def analizar(paths, salida):
    datos = {k: leer(p, k) for k, p in paths.items()}
    seg, minuto, tx, rx, uart, run = (datos[k][0] for k in ARCHIVOS)
    sg = grupo(seg, fecha)
    mg = grupo(minuto, lambda r: fecha(r, 'Minuto'))
    tg = grupo(tx, lambda r: entero(r['ID_Paquete']))
    ug = grupo(uart, lambda r: entero(r['ID_Paquete']))
    tiempos = [INICIO + timedelta(seconds=i) for i in range(N_SEG)]
    horas_min = [INICIO + timedelta(minutes=i) for i in range(N_MIN)]
    horas_vent = horas_min[::10]
    ids = {id_rtc(t) for t in horas_vent}
    validos = {}
    invalidos = 0
    inconsistentes = 0
    for t in tiempos:
        r = unico(sg, t)
        if not r:
            continue
        valores = tuple(decimal(r.get(k)) for k in SEG)
        if r.get('Valida') == '1' and all(v is not None for v in valores):
            validos[t] = valores
        elif r.get('Valida') == '0':
            invalidos += 1
        else:
            inconsistentes += 1

    minutos = []
    for t in horas_min:
        muestras = [validos[k] for j in range(60) if (k := t + timedelta(seconds=j)) in validos]
        m = unico(mg, t)
        n = len(muestras)
        r = {'FechaHora': t, 'Filas_SEG': sum(len(sg.get(t+timedelta(seconds=j), [])) for j in range(60)),
             'N_validas': n, 'N_validas_CSV': entero(m.get('N_validas')),
             'Conteo_OK': int(bool(m) and n == entero(m.get('N_validas')))}
        for j, tag in enumerate(TAGS):
            suma = sum((x[j] for x in muestras), Decimal(0))
            media = suma/n if n else None
            csv_media = decimal(m.get(MIN[j]))
            r.update({f'Suma_{tag}': suma, f'Media_{tag}': media, f'CSV_{tag}': csv_media,
                      f'OK_{tag}': int(media is not None and csv_media is not None and abs(media-csv_media) <= Decimal('0.005000001'))})
        r['Coincide'] = int(r['Conteo_OK'] and all(r[f'OK_{tag}'] for tag in TAGS))
        minutos.append(r)

    decodificados = []
    for r in rx:
        d = dict(r)
        d['ID_Paquete'] = None
        d['Payload_OK'] = 0
        try:
            b = base64.b64decode(r['frm_payload_base64'], validate=True)
            p,t,h,n,ident = struct.unpack('>HhHBI', b)
            d.update(ID_Paquete=ident, HEX_decodificado=b.hex().upper(),
                     PM_TTN=Decimal(p)/10, T_TTN=Decimal(t)/10, HR_TTN=Decimal(h)/10,
                     Minutos_validos=n, HEX_OK=int(b.hex().upper()==r['payload_hex_verificacion'].upper()),
                     Byte7_OK=int(1<=n<=10), Rango_OK=int(p<=60000 and -400<=t<=1250 and h<=1000),
                     FPort_OK=int(entero(r['f_port'])==2), ID_marca_CSV_OK=int(ident==id_rtc(fecha(r))))
            d['Payload_OK'] = int(all(d[k] for k in ('HEX_OK','Byte7_OK','Rango_OK','FPort_OK')))
            d['Error'] = '' if d['Payload_OK'] else 'VALIDACION_PAYLOAD'
        except (ValueError, struct.error, KeyError) as exc:
            d['Error'] = str(exc)
        decodificados.append(d)
    rg = grupo([r for r in decodificados if r['ID_Paquete'] is not None], lambda r:r['ID_Paquete'])
    # Un ID de ventana cuenta una sola vez; duplicados incompatibles se excluyen.
    ventanas = []
    uart_validacion = []
    rx_usados = []
    for i, t in enumerate(horas_vent):
        ident = id_rtc(t)
        rr = rg.get(ident, [])
        buenos = [r for r in rr if r['Payload_OK']]
        claves = {(r['Device_ID'], r['f_cnt'], r['HEX_decodificado']) for r in buenos}
        rec = buenos[0] if len(claves) == 1 else {}
        if rec:
            rx_usados.append(rec)
        tr = unico(tg, ident)
        ms = minutos[i*10:(i+1)*10]
        n = sum(m['N_validas'] for m in ms)
        u = ug.get(ident, [])
        comandos = [re.fullmatch(r'AT\+SENDB=(\d+),(\d+),(\d+),([0-9A-Fa-f]+)', r['Linea']) for r in u if r['Direccion']=='TX']
        comandos = [m for m in comandos if m]
        counters = [int(m.group(1)) for r in u if (m:=re.search(r'UpLinkCounter\s*=\s*(\d+)',r['Linea'],re.I))]
        ok = any(r['Direccion']=='RX' and r['Linea'].strip().upper()=='OK' for r in u)
        done = any(r['Direccion']=='RX' and r['Linea'].strip().lower()=='txdone' for r in u)
        cfs = [r for r in u if r['Direccion']=='TX' and r['Linea'].upper().startswith('AT+CFS')]
        hex_ok = bool(rec) and any(m.group(4).upper()==rec['HEX_decodificado'] and int(m.group(3))==11 and int(m.group(2))==2 for m in comandos)
        fc_ok = bool(rec) and entero(rec['f_cnt']) in counters
        uv = {'ID_Paquete': ident, 'Filas_UART':len(u), 'Comandos_SENDB':len(comandos),
              'UART_OK':int(ok),'UART_TX_Done':int(done),'UART_HEX_RX_OK':int(hex_ok),
              'UART_FCnt_RX_OK':int(fc_ok),'Consultas_CFS':len(cfs),
              'Detalle_UART':' | '.join(r['Linea'] for r in u if 'ACK' in r['Linea'] or 'CFS' in r['Linea'])}
        uart_validacion.append(uv)
        v = {'Inicio_ventana':t, 'Fin_ventana':t+timedelta(minutes=10), 'ID_Paquete':ident,
             'N_validas':n,'N_validas_TX':entero(tr.get('N_Muestras_Validas')),
             'Minutos_validos':sum(m['N_validas']>0 for m in ms),
             'TX_filas':len(tg.get(ident,[])), 'TX_marca_CSV_OK':int(bool(tr) and fecha(tr)==t), 'Aceptado':entero(tr.get('Aceptado')),
             'TX_Done':entero(tr.get('TX_Done')), 'ACK':tr.get('ACK',''),
             'Estado_TX':tr.get('Estado_TX',''), 'Detalle_TX':tr.get('Detalle',''),
             'RX_filas':len(rr), 'RX_unico':int(bool(rec)), 'RX_conflicto':int(len(claves)>1),
             'FCntUp':rec.get('f_cnt'), 'RX_marca_CSV_OK':rec.get('ID_marca_CSV_OK'), 'Minutos_payload':rec.get('Minutos_validos'),
             'PM_TX':decimal(tr.get('PM25_Promedio')), 'Resultado_RX':rec.get('resultado','')}
        for tag in TAGS:
            media = sum(m[f'Suma_{tag}'] for m in ms)/n if n else None
            val = rec.get(f'{tag}_TTN')
            v.update({f'Media_{tag}':media,f'{tag}_codificado':redondear(media,1),f'{tag}_TTN':val,
                      f'OK_{tag}':int(media is not None and val is not None and redondear(media,1)==val)})
        v['Dif_PM_TX_RX'] = abs(v['PM_TX']-v['PM_TTN']) if v['PM_TX'] is not None and v['PM_TTN'] is not None else None
        v['Payload_promedios_OK'] = int(all(v[f'OK_{tag}'] for tag in TAGS))
        v['Minutos_payload_OK'] = int(v['Minutos_validos']==v['Minutos_payload'])
        v['N_validas_TX_OK'] = int(n==v['N_validas_TX'])
        v.update(uv)
        ventanas.append(v)

    run_val = []
    for r in run:
        run_val.append({**r,'Inicio_RTC_OK':int(entero(r['Inicio_RTC'])==id_rtc(INICIO)),
                        'Fin_RTC_OK':int(entero(r['Fin_RTC'])==id_rtc(FIN)),
                        'Hora_evento':fecha(r)})
    n_tx = sum(v['TX_Done']==1 for v in ventanas)
    n_rx = sum(v['RX_unico'] for v in ventanas)
    n_match = sum(v['TX_Done']==1 and v['RX_unico']==1 for v in ventanas)
    tramas = Counter((r['Device_ID'],r['f_cnt']) for r in rx_usados)
    k = {'SEG_filas':len(seg),'SEG_esperadas':N_SEG,'SEG_faltantes':len(set(tiempos)-sg.keys()),
         'SEG_fuera_intervalo':len(set(sg)-set(tiempos)), 'SEG_duplicadas':sum(len(a)-1 for a in sg.values()),
         'SEG_validas':len(validos),'SEG_invalidas':invalidos,'SEG_inconsistentes':inconsistentes,
         'Disponibilidad_pct':100*len(validos)/N_SEG,'MIN_filas':len(minuto),
         'MIN_esperadas':N_MIN,'MIN_faltantes':len(set(horas_min)-mg.keys()),
         'MIN_fuera_intervalo':len(set(mg)-set(horas_min)), 'MIN_duplicadas':sum(len(a)-1 for a in mg.values()),
         'MIN_coinciden':sum(m['Coincide'] for m in minutos),'Ventanas_programadas':N_VENT,
         'TX_filas':len(tx),'Aceptadas_registradas':sum(v['Aceptado']==1 for v in ventanas),
         'Rechazadas_registradas':sum(v['Aceptado']==0 for v in ventanas),'TX_Done_registrado':n_tx,
         'TX_Done_desconocido':sum(v['TX_Done'] is None for v in ventanas),
         'ACK_confirmados_columna':sum(v['ACK']=='1' for v in ventanas),
         'ACK_no_determinados':sum(v['ACK'] not in ('0','1') for v in ventanas),
         'RX_filas':len(rx),'RX_unicos_programados':n_rx,'RX_con_TX_Done':n_match,
         'RX_payload_invalido':sum(not r['Payload_OK'] for r in decodificados),
         'FCnt_repetidos_entre_ID':sum(c-1 for c in tramas.values()),
         'TX_marca_CSV_coincide':sum(v['TX_marca_CSV_OK'] for v in ventanas),
         'RX_marca_CSV_coincide':sum(v['RX_marca_CSV_OK']==1 for v in ventanas),
         'RX_duplicadas_ID':sum(len(a)-1 for a in rg.values()),'RX_conflictos':sum(v['RX_conflicto'] for v in ventanas),
         'RX_ID_fuera_intervalo':sum(i not in ids for i in rg),'TX_ID_fuera_intervalo':sum(i not in ids for i in tg),
         'TX_ID_duplicados':sum(len(a)-1 for a in tg.values()),
         'PDR_reg_pct':100*n_match/n_tx if n_tx else None,'Recepcion_programados_pct':100*n_rx/N_VENT,
         'Payload_promedios_coinciden':sum(v['Payload_promedios_OK'] for v in ventanas),
         'Minutos_payload_coinciden':sum(v['Minutos_payload_OK'] for v in ventanas),
         'UART_filas':len(uart),'UART_filas_reinterpretadas':datos['uart'][1],
         'UART_ID_fuera_intervalo':sum(i not in ids for i in ug),'UART_HEX_RX_coinciden':sum(v['UART_HEX_RX_OK'] for v in ventanas),
         'UART_FCnt_RX_coinciden':sum(v['UART_FCnt_RX_OK'] for v in ventanas),'UART_consultas_CFS':sum(v['Consultas_CFS'] for v in ventanas),
         'RUN_filas':len(run), 'RUN_INICIO_OK':int(any(r['Evento']=='INICIO' and r['Hora_evento']==INICIO for r in run_val)),
         'RUN_FIN_OK':int(any(r['Evento']=='FIN' and r['Hora_evento']==FIN for r in run_val)), 'RUN_inicio_fin_RTC_OK':sum(r['Inicio_RTC_OK'] and r['Fin_RTC_OK'] for r in run_val)}
    estad = [resumen(v,[float(r[c]) for r in rx_usados if decimal(r.get(c)) is not None]) for v,c in
             [('RSSI (dBm)','rssi_dbm'),('SNR (dB)','snr_db'),('PM2.5 (ug/m3)','PM_TTN'),('Temperatura (C)','T_TTN'),('Humedad relativa (%)','HR_TTN')]]
    salida.mkdir(parents=True, exist_ok=True)
    for nombre, filas in [('VALIDACION',minutos),('CONCILIACION',ventanas),('PDR',[k]),('ESTADISTICAS',estad),
                          ('TTN_DECODIFICADO',decodificados),('UART_VALIDACION',uart_validacion),('RUN_VALIDACION',run_val),
                          ('FUENTES',[{'Archivo':p.name,'SHA256':hashlib.sha256(p.read_bytes()).hexdigest()} for p in paths.values()])]:
        escribir(salida/f'{nombre}.csv',filas)
    for clave in ('SEG_validas','SEG_invalidas','Disponibilidad_pct','MIN_coinciden','Ventanas_programadas','TX_Done_registrado',
                  'RX_unicos_programados','PDR_reg_pct','Recepcion_programados_pct','Payload_promedios_coinciden','UART_HEX_RX_coinciden','UART_FCnt_RX_coinciden'):
        print(f'{clave}: {k[clave]}')
    for v in ventanas:
        if not v['Payload_promedios_OK']:
            print('Diferencia payload:',v['Inicio_ventana'], ', '.join(t for t in TAGS if not v[f'OK_{t}']))
    print('Resultados:',salida)
    return k


def main():
    p = argparse.ArgumentParser(description=__doc__)
    base = Path(__file__).resolve().parent
    repo = base.parent/'datos_ejemplo'/'P5_Comunicacion_LoRaWAN'
    p.add_argument('--datos',type=Path,default=repo if repo.is_dir() else base)
    p.add_argument('--salida',type=Path)
    for k in ARCHIVOS:
        p.add_argument('--'+k,type=Path)
    a = p.parse_args()
    paths = {k:getattr(a,k) or a.datos/n for k,n in ARCHIVOS.items()}
    for f in paths.values():
        if not f.is_file():
            p.error(f'No existe: {f}')
    analizar(paths,a.salida or a.datos/'resultados_P5')


if __name__=='__main__':
    main()
