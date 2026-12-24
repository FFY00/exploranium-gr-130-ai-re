#!/usr/bin/env python3
"""Run the firmware through its main functions and save a sheet of screens.
  python3 scenarios.py [firmware.bin] [images_dir]
The measuring processor's answers are invented (its program has not been read), so this checks the CPU program only."""
import os, sys
from gr130 import *
from PIL import Image
rom=sys.argv[1] if len(sys.argv)>1 else FW; out=sys.argv[2] if len(sys.argv)>2 else None; shots=[]; res=[]
def new(**k):
    g=GR130(rom=rom,**k); g.sources={'Cs-137':300}; return g
def shot(g,name):
    g.png('/tmp/_gr.png' if not out else out+'/_t.png',2); shots.append(Image.open('/tmp/_gr.png' if not out else out+'/_t.png').copy())
def check(name,ok,info=''): res.append(ok); print('%-4s %s  %s'%('ok' if ok else 'FAIL',name,info))
def txt(g): return ' '.join(' '.join(g.screen()).split())
g=new(); g.go(1.5); check('start screen','Version' in txt(g),txt(g)); shot(g,'start'); g.go(6.5); check('main menu',all(w in ' '.join(g.text()) for w in ('SURVEY','ANALYSIS','DOSE METER','MAINTENANCE'))); shot(g,'menu')
g.choose('SURVEY'); g.go(6); check('survey','MEAS' in txt(g) and 'cps' in txt(g),txt(g)[:50]); shot(g,'survey'); g.long(2)
g=new(); g.go(8); g.choose('STABIL'); g.long(5)
for _ in range(40):
    g.go(5)
    if 'OK' in txt(g): break
check('stabilization with Cs-137','OK' in txt(g),txt(g)[:70]); shot(g,'stab'); g.long()
g.choose('ANALYSIS'); g.go(40); shot(g,'analysis'); check('analysis','PEAK ANALYSIS' in txt(g),txt(g)[:60])
n=None
for name in ('PEAK','NUCL'):
    try: g.choose(name); g.go(3); shot(g,name); t=txt(g); check(name.lower(),'Cs-137' in t or '66' in t,t[:90]); g.long(2)
    except Exception as e: check(name.lower(),False,repr(e)[:80])
g=new(); g.go(8); g.choose('DOSE'); g.go(2)
if 'TIMEOUT' in txt(g): shot(g,'timeout'); g.long()
g.go(8); check('dose meter','Sv' in txt(g),txt(g)[:60]); shot(g,'dose')
g=new(answers=False); g.go(20); check('no measuring processor: error 1','ERROR' in txt(g),txt(g)[:50]); shot(g,'err1')
g=new(volts=0x1e); g.go(9); check('low battery','LOW BATTERY' in txt(g),txt(g)); shot(g,'low')
g=new(); g.sources={}; g.go(8); g.choose('STABIL'); g.long(5); g.go(230); check('stabilization without a source','CANNOT FIND' in txt(g),txt(g)[:60]); shot(g,'nocs')
if out:
    w,h=shots[0].size; k=6; im=Image.new('RGB',((w+8)*k,(h+8)*-(-len(shots)//k)),'white')
    for i,s in enumerate(shots): im.paste(s,(4+i%k*(w+8),4+i//k*(h+8)))
    im.save(out+'/screens.png'); os.remove(out+'/_t.png')
print('%d of %d good'%(sum(res),len(res))); sys.exit(sum(res)!=len(res))
