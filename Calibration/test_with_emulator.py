#!/usr/bin/env python3
"""Test gr130_calibrate.py with real spectra, and with the real firmware in the emulator: test_with_emulator.py [PROGRAM.bin]"""
import datetime, json, os, struct, sys, tempfile
H = os.path.dirname(os.path.abspath(__file__)); T = H + '/../Boards/87020-cpu/GR130-V5V16F/tools'; sys.path[:0] = [H, T, H + '/../Communication/serial-port']
from gr130 import *
import gr130_calibrate as K, gr130_format as F, gr130_remote as R
ROM = sys.argv[1] if len(sys.argv) > 1 else FW; quiet = lambda *a: None
class Wire:
    def __init__(s, g): s.g = g; s.n = g.m.tx0n
    def write(s, b): s.g.send0(b)
    def read(s, sec): s.g.go(sec); o = s.g.tx0(s.n); s.n = s.g.m.tx0n; return o
def txt(g): return ' '.join(' '.join(g.screen()).split())

# 1. real spectra of serial 9955. The energies come only from the fit
real = [r for r in json.load(open(T + '/real_spectra.json')) if r['unit'] == 'serial 9955']; pts = []
for r, src in ((real[-2], ['Cs-137', 'K-40']), (real[-1], ['Co-60'])):
    h = dict(range='1.5 MeV', energy=r['energy'], fwhm=r['width'], peak=110., gain=120)
    for e in K.energies(src): p = K.find_peak(h, r['counts'], e); p['h'] = h; pts.append(p); print('real spectrum: %7.1f keV at %6.2f, width %.1f %%' % (e, p['ch'], p['width']))
old = dict(e0=-7.435, e1=11.771, e2=.007288, dose_factor=100, nai_constant=35., gm_c0=0, gm_c1=0, gm_c2=0, gm_c3=0)
new = K.fit(pts, old, quiet); assert all(abs(K.kev([new['e0'], new['e1'], new['e2']], p['ch']) / p['true'] - 1) < .006 for p in pts); assert not K.problems(new)
print('real spectra: fitted to better than 0.6 %%, E0 %.3f  E1 %.4f  E2 %.5f' % (new['e0'], new['e1'], new['e2']))

# 2. the whole job on the emulated instrument. Its settings get a wrong energy calibration first
def capture(g, src, sec=60, r3=0):
    g.sources = {src: 400}; g.range3 = r3; g.xset(0xFE04, bytes([r3])); g.xset(0xFE01, struct.pack('>H', sec)); g.choose('ANALYSIS'); g.go(1)
    if 'TIMEOUT' in txt(g): g.long()
    g.go(sec + 8); n = g.m.tx0n; g.choose('OUTPUT'); g.key(UP); g.go(3); d = g.tx0(n); g.choose('MAIN'); return d
g = GR130(rom=ROM); g.go(8); true = struct.unpack('<3f', bytes(g.m.rom[0xFF70:0xFF7C])); g.xset(0xFE1A, struct.pack('<3f', true[0] + 9, true[1] * 1.03, true[2] - .002))
g.sources = {'Cs-137': 400}; g.choose('STABIL'); g.long(5)
while 'OK' not in txt(g): g.go(5)
g.long()
if 'SET UP' not in txt(g): g.choose('MAIN')
with tempfile.TemporaryDirectory() as tmp:
    pts = []
    for s in 'Am-241', 'Cs-137', 'Co-60', 'K-40':
        f = tmp + '/' + s; open(f, 'wb').write(capture(g, s)); pts += K.measure(f, [s], print)
    assert not K.check(tmp + '/Cs-137', ['Cs-137'], quiet)
    g.choose('MAINT'); g.choose('REMOTE'); r = R.Remote(Wire(g)); r.connect(); saved = F.parameters(r.get()); new = K.fit(pts, saved)
    assert not K.problems(new)
    for c in 5, 30, 55, 100: assert abs(K.kev((new['e0'], new['e1'], new['e2']), c) / K.kev(true, c) - 1) < .02, c
    new['dose_factor'] = 107; new['analysis_time'] = 999                              # the time must NOT be taken over
    K.write(r, new, tmp + '/before.json', ask=None); assert K.load(tmp + '/before.json') == saved
    now = F.parameters(r.get()); assert now['analysis_time'] == saved['analysis_time'] and now['dose_factor'] == 107
    assert not K.write(r, new, tmp + '/again.json', quiet, None)                     # nothing left to change
    r.p.write(b'R'); g.go(2); g.choose('MAIN') if 'SURVEY' not in txt(g) else None
    # still there after switching off and on, and the unit's own screens are right again
    keep = bytes(g.m.nv); t = g.t0 + datetime.timedelta(seconds=g.m.cyc / CYC + 60); g = GR130(rom=ROM, nvram=keep, when=t); g.go(8); assert abs(struct.unpack('<f', g.x(0xFE1E, 4))[0] - new['e1']) < 1e-5
    open(tmp + '/co', 'wb').write(capture(g, 'Co-60')); assert K.check(tmp + '/co', ['Co-60'], print)
    g.choose('ANALYSIS'); g.go(70); g.choose('PEAK'); g.go(3); print('screen of the instrument:', txt(g))
    # refusals
    for k, v in (('e1', 12.5), ('e2', float('nan')), ('dose_factor', 0)):
        try: K.write(None, dict(new, **{k: v}), tmp + '/no.json', quiet, None); raise SystemExit('not refused: ' + k)
        except ValueError: pass
    # 3. a changed program chip starts, and DEFAULT then gives the new constants
    rom = K.chip(open(ROM, 'rb').read(), new); g = GR130(rom=rom); g.go(8); assert 'SURVEY' in txt(g) and abs(struct.unpack('<f', g.x(0xFE1E, 4))[0] - new['e1']) < 1e-5; print('changed program chip: starts, new constants in use')
# 4. the live gain, while somebody turns P4
g = GR130(rom=ROM); g.go(8); g.sources = {'Cs-137': 400}; g.gain0 = 225; g.choose('STABIL'); w = Wire(g); g.key(LEFT); lines = []
K.monitor(w, lines.append, lambda: len(lines) > 3); g.gain0 = 130; K.monitor(w, lines.append, lambda: len(lines) > 9); print('\n'.join(l for l in lines if 'peak' in l))
assert 'turn P4' in lines[2] and lines[-1].endswith('good')
print('all calibration tests pass')
