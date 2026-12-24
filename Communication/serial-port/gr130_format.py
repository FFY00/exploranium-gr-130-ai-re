#!/usr/bin/env python3
"""Decode what a GR-130 sends: spectra, survey and dose records, parameters and nuclide libraries.
The formats are described in README.md. Needs nothing but Python.

  python3 gr130_format.py capture.bin            list the records
  python3 gr130_format.py capture.bin out_dir    also write one CSV file for each record"""
import csv, os, struct, sys
UNIT={'R':'R','G':'Gy','S':'Sv','I':'?'}
def xor(b,x=0):
    for v in b: x^=v
    return x
def bcd(v): return (v>>4)*10+(v&15)
def header(b):
    """the 47 bytes in front of every record"""
    if b[:4]!=b'ZZZZ': raise ValueError('no ZZZZ')
    ln,=struct.unpack('<H',b[4:6]); y,mo,d,h,mi,s=(bcd(v) for v in b[7:13])
    t,=struct.unpack('<H',b[14:16]); pk,fw=struct.unpack('<HH',b[18:22])
    gm,ser,ver=struct.unpack('<IHH',b[23:31])
    return dict(length=ln,type=chr(b[6]),time='%04d-%02d-%02d %02d:%02d:%02d'%(2000+y if y<80 else 1900+y,mo,d,h,mi,s) if mo<13 and h<24 else 'clock not valid: '+b[7:13].hex(' '),
        battery=b[13]/10,seconds=t,range='3.0 MeV' if b[16] else '1.5 MeV',gain=b[17],peak=pk/10,fwhm=fw/10,
        unit=UNIT.get(chr(b[22]),'?'),gm=gm,serial=ser,version=ver/100,energy=struct.unpack('<3f',b[32:44]))
def energy(h,ch):
    """keV at a channel (channels count from 0 here)"""
    c=ch/(2 if h['range'][0]=='1' else 1); a,b,q=h['energy']; return a+b*c+q*c*c
def records(data):
    """yield (header, content, checksum good) for each record in a byte string"""
    p=data.find(b'ZZZZ')
    while p>=0 and p+48<=len(data):
        h=header(data[p:p+48]); k=h['type']; n=h['length']
        if k in 'SD' and n<48 and p+n+65536<=len(data) and xor(data[p:p+n+65536])==0: n+=65536   # the length has only 16 bits
        live=n==0 and k in 'SD'       # output while measuring: no length, and no check byte
        if k not in 'ASD' or (n<48 and not live): p=data.find(b'ZZZZ',p+4); continue
        e=p+n
        if live or n==48 or (k in 'SD' and data[e:e+4] not in (b'',b'ZZZZ')):
            q=data.find(b'ZZZZ',p+47); e=q if q>=0 else len(data)
        body=data[p+47:e if live else e-1]; ok=None if live else e<=len(data) and xor(data[p:e])==0
        if k=='A':
            live,=struct.unpack('<I',body[:4]); c=dict(live=live/1000,counts=[0,0]+list(struct.unpack('<254H',body[4:512])))
        elif k=='S': c=dict(cps=[struct.unpack('<I',body[i:i+4])[0] for i in range(0,len(body)-3,4)])
        else: c=dict(dose=[struct.unpack('<f',body[i:i+4])[0] for i in range(0,len(body)-3,4)])
        yield h,c,ok
        p=data.find(b'ZZZZ',e)
PARAMS=[('contrast','B'),('analysis_time','H'),('live_or_clock','B'),('range','B'),('audio','B'),('mode','B'),('display','B'),('repeat_time','H'),
 ('roi_from_1.5','4s'),('roi_from_3.0','4s'),('roi_to_1.5','4s'),('roi_to_3.0','4s'),('e0','f'),('e1','f'),('e2','f'),
 ('survey_period','B'),('survey_scale','H'),('survey_sound','B'),('survey_output','B'),('survey_alarm','H'),
 ('dose_period','B'),('dose_unit','B'),('dose_output','B'),('dose_average','B'),('dose_samples','B'),('dose_alarm','H'),
 ('nai_constant','f'),('dose_factor','B'),('gm_c0','f'),('gm_c1','f'),('gm_c2','f'),('gm_c3','f'),('battery','B')]
def parameters(b):
    r={};p=0
    for n,t in PARAMS:
        k=struct.calcsize('<'+t); v,=struct.unpack(('>' if t=='H' else '<')+t,b[p:p+k]); r[n]=list(v) if t=='4s' else v; p+=k
    return r
def pack_parameters(r): return b''.join(struct.pack(('>' if t=='H' else '<')+t,bytes(r[n]) if t=='4s' else r[n]) for n,t in PARAMS)
def library(b):
    r=dict(name=b[:16].decode('latin1').strip(),nuclides=[]); p=17
    while p+20<=len(b) and b[p]!=0xFF:
        need,first=b[p],b[p+1]; r['nuclides'].append(dict(name=b[p+12:p+20].split(b'\0')[0].decode('latin1').strip(),need=need,first=first,
            lines=[v for v in struct.unpack('>5h',b[p+2:p+12]) if v])); p+=20
    return r
def pack_library(r):
    o=r['name'].encode('latin1')[:16].center(16)+b'\0'
    for n in r['nuclides']:
        l=(list(n['lines'])+[0]*5)[:5]; o+=bytes([n['need'],n['first']])+struct.pack('>5h',*l)+n['name'].encode('latin1')[:7].ljust(7)+b'\0'
    return o+b'\xff'
def main(a):
    d=open(a[1],'rb').read()
    if len(a)>2: os.makedirs(a[2],exist_ok=True)
    for i,(h,c,ok) in enumerate(records(d)):
        n=dict(A='spectrum',S='survey',D='dose')[h['type']]; v=c.get('counts') or c.get('cps') or c.get('dose') or []
        print('%3d %-8s %s  serial %d  version %.2f  %d values  %s'%(i+1,n,h['time'],h['serial'],h['version'],len(v),'live, no checksum' if ok is None else 'checksum good' if ok else 'CHECKSUM BAD'))
        if len(a)>2:
            with open('%s/%03d-%s.csv'%(a[2],i+1,n),'w',newline='') as f:
                w=csv.writer(f)
                for k,x in h.items(): w.writerow(['# '+k,x])
                if n=='spectrum': w.writerow(['# live',c['live']]); w.writerow(['channel','keV','counts']); w.writerows([k,round(energy(h,k),1),x] for k,x in enumerate(v))
                else: w.writerow(['number','cps' if n=='survey' else 'n'+h['unit']+'/h']); w.writerows(enumerate(v,1))
if __name__=='__main__':
    if len(sys.argv)<2: sys.exit(__doc__)
    main(sys.argv)
