#!/usr/bin/env python3
"""Run the remote client and the decoder against the real firmware in the emulator."""
import os, sys
H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H,H+'/../../Boards/87020-cpu/GR130-V5V16F/tools']
from gr130 import *
import gr130_remote as R, gr130_format as F
class Wire:
    def __init__(s,g): s.g=g; s.n=g.m.tx0n
    def write(s,b): s.g.send0(b)
    def read(s,sec): s.g.go(sec); o=s.g.tx0(s.n); s.n=s.g.m.tx0n; return o
g=GR130(); g.sources={'Cs-137':300}; g.go(8); g.choose('MAINT'); g.choose('REMOTE')
r=R.Remote(Wire(g)); r.connect(); assert r.version()==5.16
p=r.get(); d=F.parameters(p); print(p.hex(' ')); print(d)
assert F.pack_parameters(d)==p and d['analysis_time']==30
d['analysis_time']=45; r.set(F.pack_parameters(d)); assert F.parameters(r.get())['analysis_time']==45
f=F.library(g.x(0xE000,17+20*19+1)); assert len(f['nuclides'])==19
new=R.specview_library('Test\r\n1 1 662 30 197 431 0 Cs-137\r\n2 2 1173 1332 221 0 0 Co-60\r\nEND')
b=F.pack_library(new); r.library(b); assert g.x(0xE000,len(b))==b; assert F.library(b)==new
r.key('down'); g.go(1); print('selected after a remote key press:',g.selected())
for f,ser,ver,cps in ('5.16',1475,5.16,[82,93,99,110]),('5.15',1502,5.15,[89,96,102,84]):      # recorded from the real instrument
    (h,c,ok),=F.records(open(H+'/../../Research/unit-1475-2024/live-survey-%s.bin'%f,'rb').read()); assert (h['serial'],h['version'],c['cps'],ok)==(ser,ver,cps,None)
print('all remote tests pass')
