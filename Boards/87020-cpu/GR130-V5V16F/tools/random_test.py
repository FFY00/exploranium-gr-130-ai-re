#!/usr/bin/env python3
"""Press random buttons, change settings, sources and faults, and see if the firmware ever goes wrong.

random_test.py SEED SECONDS [PROGRAM.bin]     prints every screen that was seen, and any crash"""
import sys,random,time,struct
from gr130 import *
seed=int(sys.argv[1]); T=float(sys.argv[2]); ROM=sys.argv[3] if len(sys.argv)>3 else FW; R=random.Random(seed); t0=time.time(); cov=bytearray(0x20000); seen={}; hist=[]
def cmd_fault(s,c):
    if s.fault and R.random()<s.fault: s.nf+=1; return
    GR130.command(s,c)
while time.time()-t0<T:
    g=GR130(rom=ROM,when=datetime.datetime(2024,R.randint(1,12),R.randint(1,28),R.randint(0,23),59)); g.fault=0; g.nf=0; g.slave=cmd_fault
    if R.random()<.4:
        g.go(5)
        for off,v in ((4,R.randint(0,1)),(6,R.randint(0,2)),(7,R.randint(0,1)),(3,R.randint(0,1)),(42,R.randint(0,2)),(46,R.randint(0,2)),(47,R.randint(0,2)),(48,R.randint(0,1)),(73,R.randint(0,1)),(38,R.randint(1,10)),(45,R.randint(1,10))): g.xset(0xFE00+off,bytes([v]))
        g.xset(0xFE01,struct.pack('>H',R.choice((5,10,20)))); g.xset(0xFE2B,struct.pack('>H',R.choice((0,100)))); g.xset(0xFE32,struct.pack('>H',R.choice((0,1)))); 
    g.go(4); rem=False
    for step in range(R.randint(50,260)):
        if time.time()-t0>T: break
        x=R.random()
        if x<.05: g.sources={n:R.choice((0,30,300,3000)) for n in R.sample(sorted(set(LINES)-{'none'}),2)}; g.range3=R.randint(0,1)
        elif x<.06: g.dead=R.choice((0,0,.3,.75)); g.background=R.choice((60,60,0,1,500))
        elif x<.065: g.fault=R.choice((0,.02))
        elif x<.07: g.set_battery(R.choice((0x3c,0x34,0x2a,0x26,0x1f)))
        if rem and R.random()<.7: 
            b=R.choice(b'\x10\x11\x12\x13\x30\x31\x32\x33\xb2\xb2\xb2VPMMR'); g.send0(bytes([b])); g.go(1); hist.append('r%02X'%b); rem=b!=0x52
        else:
            k=R.choice((LEFT,RIGHT,RIGHT,DOWN,DOWN,DOWN,DOWN,UP)); h=R.choice((.15,.15,.15,2,2,4)) if k!=UP else R.choice((.15,.15,.15,.15,.15,1.5)); hist.append('%d/%g'%(k,h)); g.key(k,hold=h)
        if R.random()<.15: g.go(R.choice((2,5,12,30)))
        s=' '.join(' '.join(g.screen()).split())
        if 'WAITING FOR PC' in s and R.random()<.8: g.send0(b'U'); g.go(1); rem=True
        sig=''.join(c for c in s if not c.isdigit())[:60]
        if sig not in seen: seen[sig]=' '.join(hist[-6:])
        if g.m.err or not 0x20<=g.m.sfr[0x81]<=0xFF: print('ERR',seed,step,g.m.err,hex(g.m.sfr[0x81]),hist[-8:],s[:80]); break
    for a,v in enumerate(g.m.exe):
        if v: cov[a]=1
print('\n'.join(sorted(seen))); print('%d different screens, %d different instructions run'%(len(seen),sum(cov)))
