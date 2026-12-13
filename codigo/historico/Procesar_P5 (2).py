"""P5 - Avenida Ejército: procesamiento y análisis de los registros del 18 de noviembre de 2026.
Python 3. Lectura de archivos de entrada y generación de resultados independientes.
Uso: python Procesar_P5.py --seg PM25SEG.csv --min PM25MIN.csv --tx LORA_TX.csv --rx TTN_UPLINKS.csv
Se pueden omitir las opciones si los cuatro CSV (uno por prefijo) están junto al script.
Validación de consistencia de los CSV y cálculo de indicadores según los registros disponibles.
"""
import argparse, base64, csv, hashlib, math, statistics, struct
from collections import defaultdict
from datetime import datetime, timedelta, timezone
from pathlib import Path

START = datetime(2026, 11, 18, 7, 30)
END = START + timedelta(hours=9)
VARS = ('PM2.5','Temperatura','Humedad')
TOL = 0.005000001

def read(path):
    with open(path, encoding='utf-8-sig', newline='') as f:
        reader=csv.DictReader(f, delimiter=csv.Sniffer().sniff(f.read(4096), delimiters=',;').delimiter)
        f.seek(0); reader.fieldnames=None
        rows=[{k.strip(): (v.strip() if v is not None else '') for k,v in row.items()} for row in reader]
    return rows

def stamp(row):
    d=row['Fecha']; d=datetime.strptime(d,'%Y-%m-%d' if '-' in d else '%d/%m/%Y').date()
    return datetime.combine(d,datetime.strptime(row['Hora'],'%H:%M:%S').time())

def label(t): return t.isoformat(sep=' ')
def number(v):
    try:
        x=float(v); return x if math.isfinite(x) else None
    except (TypeError,ValueError): return None

def mean(a): return statistics.mean(a) if a else None
def diff(a,b): return abs(a-b) if a is not None and b is not None else None
def flag(a,tol=TOL): return int(a<=tol) if a is not None else None

def indexed(rows, field):
    out={}
    for row in rows:
        k=field(row)
        if k in out: raise ValueError(f'Identificador duplicado: {k}')
        out[k]=row
    return out

def analyze(paths):
    seg,minute,tx,rx=[read(p) for p in paths]
    sidx=indexed(seg,stamp); midx=indexed(minute,stamp); tidx=indexed(tx,lambda r:r['ID paquete'].upper())
    scheduled={START+timedelta(seconds=i) for i in range(32400)}
    extra=len(set(sidx)-scheduled); missing=len(scheduled-set(sidx))
    minutes=[]; windows=[]; reception=[]; rgroup=defaultdict(list)
    for row in rx:
        b=base64.b64decode(row['frm_payload_base64'],validate=True)
        if len(b)!=11: raise ValueError('Longitud payload distinta de 11')
        p,t,h,n,ident=struct.unpack('>HhHBI',b)
        key=f'{ident:08X}'
        rec={'FechaHora':label(stamp(row)),'ID':key,'FCntUp':int(row['f_cnt']),'FPort':int(row['f_port']), 'Base64':row['frm_payload_base64'],'HEX_CSV':row['payload_hex_verificacion'],'HEX_decodificado':b.hex().upper(),'HEX_OK':int(b.hex().upper()==row['payload_hex_verificacion'].upper()),'PM_TTN':p/10,'T_TTN':t/10,'HR_TTN':h/10,'Minutos_validos_payload':n,'Byte7_OK':int(1<=n<=10),'ID_RTC_OK':int(ident==int(stamp(row).replace(tzinfo=timezone.utc).timestamp())),'Rango_OK':int(p<=60000 and -400<=t<=1250 and h<=1000),'RSSI':float(row['rssi_dbm']),'SNR':float(row['snr_db']),'Device_ID':row['Device_ID'],'Gateway_ID':row['gateway_id'],'Frecuencia_MHz':float(row['frecuencia_mhz']),'Data_rate':row['data_rate']}
        reception.append(rec); rgroup[key].append(rec)
    for i in range(540):
        t=START+timedelta(minutes=i); rows=[sidx.get(t+timedelta(seconds=j)) for j in range(60)]
        m=midx.get(t,{})
        nums=[[number(r.get(v)) for r in rows if r is not None] for v in VARS]
        nums=[[x for x in col if x is not None] for col in nums]
        entry={'FechaHora':label(t),'Filas_SEG':sum(r is not None for r in rows)}
        for tag,v,col in zip(('PM','T','HR'),VARS,nums):
            a=mean(col); b=number(m.get(v)); d=diff(a,b)
            entry.update({f'N_{tag}':len(col),f'Suma_{tag}':sum(col),f'Media_{tag}':a,f'CSV_{tag}':b,f'Dif_{tag}':d,f'OK_{tag}':flag(d)})
        minutes.append(entry)
    for i in range(54):
        t=START+timedelta(minutes=(i+1)*10); key=f'{int(t.replace(tzinfo=timezone.utc).timestamp()):08X}'
        row=tidx.get(key,{}); ms=minutes[i*10:(i+1)*10]; rr=rgroup.get(key,[]); r=rr[0] if len(rr)==1 else {}
        w={'FechaHora':label(t),'ID':key,'TX_registro':int(bool(row)),'Hora_TX_OK':int(bool(row) and stamp(row)==t),'Aceptado':number(row.get('Aceptado')),'TX_Done':number(row.get('TX Done')),'ACK':number(row.get('ACK')),'Estado_TX':row.get('Estado','SIN_REGISTRO'),'RX_filas':len(rr),'RX_unico':int(bool(rr)),'FCntUp':r.get('FCntUp'),'FPort_TX':number(row.get('FPort')),'Bytes_TX':number(row.get('Bytes')),'FPort_RX':r.get('FPort'),'HEX_OK':r.get('HEX_OK'),'Byte7_OK':r.get('Byte7_OK'),'ID_RTC_OK':r.get('ID_RTC_OK'),'Minutos_payload':r.get('Minutos_validos_payload')}
        for tag in ('PM','T','HR'):
            n=sum(m[f'N_{tag}'] for m in ms); sm=sum(m[f'Suma_{tag}'] for m in ms); a=sm/n if n else None
            w[f'N_{tag}']=n; w[f'Media_{tag}']=a; w[f'TTN_{tag}']=r.get(f'{tag}_TTN'); w[f'Dif_TTN_{tag}']=diff(a,w[f'TTN_{tag}'])
        w['PM_TX']=number(row.get('PM2.5 promedio')); w['Dif_PM_TX']=diff(w['Media_PM'],w['PM_TX']); w['Dif_PM_TX_RX']=diff(w['PM_TX'],w['TTN_PM'])
        w['Estado_conciliacion']='RECIBIDO' if rr and row else ('RX_SIN_TX' if rr else ('RECHAZADO_REGISTRADO' if w['Aceptado']==0 else 'SIN_RX_REGISTRADO'))
        windows.append(w)
    accepted=sum(w['Aceptado']==1 for w in windows); rejected=sum(w['Aceptado']==0 for w in windows); done=sum(w['TX_Done']==1 for w in windows); unknown=sum(w['TX_Done'] is None for w in windows)
    received=sum(w['RX_unico'] for w in windows); matched=sum(w['TX_Done']==1 and w['RX_unico']==1 for w in windows)
    outside_rx=sum(k not in {w['ID'] for w in windows} for k in rgroup); outside_tx=sum(k not in {w['ID'] for w in windows} for k in tidx)
    metrics={'SEG_filas':len(seg),'SEG_faltantes':missing,'SEG_fuera_intervalo':extra,'MIN_filas':len(minute),'TX_filas':len(tx),'RX_filas':len(rx),'Ventanas_programadas':54,'Aceptadas_registradas':accepted,'Rechazadas_registradas':rejected,'TX_Done_registrado':done,'TX_Done_desconocido':unknown,'RX_unicos_programados':received,'RX_con_TX_Done':matched,'RX_ID_fuera_intervalo':outside_rx,'TX_ID_fuera_intervalo':outside_tx,'PDR_condicionado_pct':100*matched/done if done else None,'Recepcion_programados_pct':100*received/54,'PDR_RF_verificado':None}
    for tag in ('PM','T','HR'):
        metrics[f'MIN_{tag}_coinciden']=sum(m[f'OK_{tag}']==1 for m in minutes)
    stats=[]
    for v in ('RSSI','SNR','PM_TTN','T_TTN','HR_TTN'):
        a=[r[v] for r in reception]; stats.append({'Variable':v,'N':len(a),'Media':mean(a),'Min':min(a) if a else None,'Max':max(a) if a else None,'DE_muestral':statistics.stdev(a) if len(a)>1 else None})
    return minutes,windows,reception,metrics,stats

def write(path,rows):
    if not rows:return
    with path.open('w',encoding='utf-8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)

def main():
    p=argparse.ArgumentParser(description=__doc__); base=Path(__file__).resolve().parent
    for arg in ('seg','min','tx','rx'):p.add_argument('--'+arg,type=Path)
    p.add_argument('--salida',type=Path,default=base/'resultados_P5'); a=p.parse_args()
    paths=[]
    for arg,prefix in zip(('seg','min','tx','rx'),('PM25SEG','PM25MIN','LORA_TX','TTN_UPLINKS')):
        val=getattr(a,arg)
        if val is None:
            matches=list(base.glob(prefix+'*.csv'))
            if len(matches)!=1:p.error(f'Indique --{arg}: se requiere un CSV {prefix}')
            val=matches[0]
        paths.append(val)
    m,w,r,k,s=analyze(paths); a.salida.mkdir(parents=True,exist_ok=True)
    write(a.salida/'VALIDACION.csv',m);write(a.salida/'CONCILIACION.csv',w);write(a.salida/'PDR.csv',[k]);write(a.salida/'ESTADISTICAS.csv',s);write(a.salida/'TTN_DECODIFICADO.csv',r)
    write(a.salida/'FUENTES.csv',[{'Archivo':p.name,'SHA256':hashlib.sha256(p.read_bytes()).hexdigest()} for p in paths])
    print('P5 - Avenida Ejercito | Resumen de procesamiento')
    print(f"Ventanas programadas: {k['Ventanas_programadas']}")
    print(f"Transmisiones registradas (TX Done): {k['TX_Done_registrado']}")
    print(f"Recepciones registradas: {k['RX_unicos_programados']}")
    if k['PDR_condicionado_pct'] is not None:
        print(f"PDR segun registros CSV: {k['PDR_condicionado_pct']:.2f} %")
    else:
        print('PDR segun registros CSV: N/D (TX Done = 0).')
    print(f"Recepcion respecto a ventanas programadas: {k['Recepcion_programados_pct']:.2f} %")
    print(f'Resultados: {a.salida}')
    print('Procesamiento finalizado.')
if __name__=='__main__':main()
