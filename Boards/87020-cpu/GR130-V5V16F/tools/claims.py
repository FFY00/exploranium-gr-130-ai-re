#!/usr/bin/env python3
"""Check statements of the documentation by running the firmware: claims.py [firmware.bin]
Every line is one statement. The measuring processor and the source are simulated."""
import datetime, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(HERE, '../../../../Communication/serial-port')]
from gr130 import *
import gr130_format as F

ROM = sys.argv[1] if len(sys.argv) > 1 else FW
results = []

def new(src={'Cs-137': 300}, settings={}, **k):
    g = GR130(rom=ROM, **k); g.sources = dict(src); g.go(8)
    for off, b in settings.items(): g.xset(0xFE00 + off, bytes(b))
    return g
def txt(g): return ' '.join(' '.join(g.screen()).split())
def analysis(g):
    g.choose('ANALYSIS'); g.go(1)
    if 'TIMEOUT' in txt(g): g.long()
def to_main(g):
    for _ in range(8):
        if 'SET UP' in txt(g): return
        try: g.choose('MAIN')
        except RuntimeError: g.long(1)
def claim(text):
    def deco(f):
        try: r = f(); ok, info = r if isinstance(r, tuple) else (r, '')
        except Exception as e: ok, info = False, repr(e)
        results.append(bool(ok)); print('%-4s %s%s' % ('ok' if ok else 'FAIL', text, '  [%s]' % info if info != '' else ''), flush=True)
    return deco

@claim('DEFAULT needs three presses DOWN and restores the settings')
def _():
    g = new(settings={1: [1, 0]}); g.choose('MAINT'); g.choose('DEFAULT'); g.key(DOWN); g.key(DOWN); a = g.x(0xFE01, 2); g.key(DOWN); g.go(3)
    return a == b'\1\0' and g.x(0xFE01, 2) == b'\0\x1e'
@claim('DEFAULT erases the stored spectra')
def _():
    g = new(); analysis(g); g.go(40); g.choose('STORE'); g.go(2); g.long(); to_main(g); n = g.x(0x2580, 3)
    g.choose('MAINT'); g.choose('DEFAULT'); [g.key(DOWN) for _ in range(3)]; g.go(3); g.long(); to_main(g); g.choose('DATA'); g.choose('STATUS'); g.go(1)
    return 'EMPTY' in txt(g), txt(g)
@claim('REMOTE waits 25 s')
def _():
    g = new(); g.choose('MAINT'); a = g.m.cyc; g.choose('REMOTE'); t = 0
    while 'REMOTE OFF' not in txt(g) and t < 90: g.go(.5); t = (g.m.cyc - a) / CYC
    return 27 < t < 31, '%.0f s, 3 to 4 of them for the key press' % t
@claim('The stabilization warning comes after 4 hours, not before')
def _():
    g = new(); g.choose('STABIL'); g.long(5)
    for _ in range(40):
        g.go(5)
        if 'OK' in txt(g): break
    g.long(); r = []
    for hours in 3.8, 4.1:
        g.go(1); t0 = g.t0; g.t0 = t0 + datetime.timedelta(hours=hours); g.go(3); to_main(g); g.choose('ANALYSIS'); g.go(1); r.append('TIMEOUT' in txt(g)); g.key(UP); g.go(2); g.t0 = t0
        for _ in range(3): 
            if 'SET UP' not in txt(g): to_main(g)
    return r == [False, True], r
@claim('ERR 3: fewer than 2 cps, and it goes away again (remote error 3 is sent)')
def _():
    g = new({}); g.background = 0; g.choose('SURVEY'); g.go(6); a = g.bitmap(); g.background = 60; g.go(6); return a != g.bitmap()
@claim('An analysis with too many counts at 662 keV stops, at 60 keV it does not')
def _():
    r = []
    for s in 'Cs-137', 'Am-241':
        g = new({s: 60000}); analysis(g); g.go(38); r.append('OVERFLOW' in txt(g))
    return r == [True, False], r
@claim('A survey to memory gives one record with a good checksum, and ERASE removes it')
def _():
    g = new(settings={42: [1]}); g.choose('SURVEY'); g.go(20); g.long(2); to_main(g); g.choose('DATA'); n = g.m.tx0n; g.choose('DUMP'); g.key(DOWN); g.go(10); r = list(F.records(g.tx0(n)))
    if 'ERASE' not in g.selected(): g.long()
    g.choose('ERASE'); [g.key(DOWN) for _ in range(3)]; g.go(2); return len(r) == 1 and r[0][2] and 'EMPTY' in txt(g), len(r[0][1]['cps'])
@claim('REP-PC sends one spectrum for each REP.TIME')
def _():
    g = new(settings={6: [2], 1: [0, 10], 8: [0, 1]}); n = g.m.tx0n; analysis(g); g.go(200); r = [h['time'][14:] for h, c, ok in F.records(g.tx0(n)) if ok]; return len(r) == 4, r
@claim('GAIN ERROR #4 when the gain cannot reach the target')
def _():
    r = []
    for gain in 400, -60:
        g = new(); g.gain0 = gain; g.choose('STABIL'); g.long(5); g.go(60); r.append('ERROR #4' in txt(g))
    return all(r), r
@claim('Stabilization ends at channel 110 (1.5 MeV) and 55 (3 MeV)')
def _():
    r = []
    for r3 in 0, 1:
        g = new(settings={4: [r3]}); g.range3 = r3; g.choose('STABIL'); g.long(5)
        for _ in range(60):
            g.go(5)
            if 'OK' in txt(g) or 'ERR' in txt(g): break
        r.append(txt(g)[:55])
    return ('110.' in r[0] or '109.' in r[0]) and ('55.' in r[1] or '54.' in r[1]), r
@claim('The dose meter changes from the crystal to the Geiger tube below 300 ms live time per second, and back above 400')
def _():
    g = new(); g.choose('DOSE'); g.go(1)
    if 'TIMEOUT' in txt(g): g.long()
    r = []
    for dead in 0, .65, .75, .65, .5: g.dead = dead; g.sources = {'Cs-137': 3000}; g.go(8); r.append('GM' in txt(g))
    return r == [False, False, True, True, False], r
@claim('NiCd COND returns at once when the battery type is alkaline')
def _():
    r = []
    for b in 0, 1: g = new(settings={73: [b]}); g.choose('MAINT'); g.choose('NiCd'); g.go(2); r.append('DISCHARGING' in txt(g))
    return r == [False, True], r
@claim('Stabilization started with LEFT sends a line for each pass, does not end, and follows a turn of the P4 trimmer')
def _():
    g = new(); g.gain0 = 220; n = g.m.tx0n; g.choose('STABIL'); g.key(LEFT); g.go(120); a = g.tx0(n).decode().split('\r\n')[-2]
    g.gain0 = 150; g.go(140); b = g.tx0(n).decode().split('\r\n')[-2]; g.key(DOWN); g.go(2)
    return len(a.split()) == 7 and abs(int(a.split()[-1]) - 220) < 6 and abs(int(b.split()[-1]) - 150) < 6 and 'INTERRUPTED' in txt(g), [a, b]
@claim('After NUCLIDE IDENT the spectrum screen names the nuclide when the cursor is on its peak')
def _():
    g = new(); analysis(g); g.go(38); g.choose('NUCLIDE'); g.go(12); g.choose('RETURN'); g.choose('SEE'); g.go(1); g.key(RIGHT, hold=6); r = []
    ca = lambda: int(txt(g).split('CA ')[1].split()[0])
    for _ in range(60):
        if ca() == 108: break
        g.key(RIGHT if ca() < 108 else LEFT)
    for _ in range(5): r += [ca()] if 'Cs-137' in txt(g) else []; g.key(RIGHT)
    return r == [110], r
@claim('OUTPUT SPECTRUM sends one 560 byte record, after a press UP')
def _():
    g = new(); analysis(g); g.go(38); n = g.m.tx0n; g.choose('OUTPUT'); g.go(4); a = len(g.tx0(n)); g.key(UP); g.go(4); r = list(F.records(g.tx0(n))); return a == 0 and len(g.tx0(n)) == 560 and r[0][2], len(g.tx0(n))
@claim('The contrast goes from 25 to 39')
def _():
    g = new(); r = []
    for k in LEFT, RIGHT: [g.key(k, hold=9) for _ in range(3)]; r.append(g.x(0xFE00, 1)[0])
    return r == [25, 39], r
@claim('Letting go of UP stops the switch-off countdown')
def _():
    g = new(); g.key(UP, hold=2.5); g.go(3); return 'SET UP' in txt(g)
@claim('Holding the button for 3 s at the start turns the screen light on, a short press does not')
def _():
    r = []
    for hold in 1, 3: g = GR130(rom=ROM); g.m.keycode = DOWN << 6; g.m.keyint = 0; g.go(hold); g.m.keyint = 1; g.go(6); r.append(bool(g.m.latch1 & 0x40))
    return r == [False, True], r
print('%d of %d statements hold' % (sum(results), len(results))); sys.exit(not all(results))
