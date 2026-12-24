#!/usr/bin/env python3
"""Compare gr130_library.py with the real firmware in the emulator: test_with_emulator.py [PROGRAM.bin] [number of random tests]"""
import os, random, struct, sys, tempfile
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H, H + '/../Boards/87020-cpu/GR130-V5V16F/tools', H + '/../Communication/serial-port']
from gr130 import *
import gr130_library as L, gr130_format as F, gr130_remote as R
ROM = sys.argv[1] if len(sys.argv) > 1 else FW; TRIALS = int(sys.argv[2]) if len(sys.argv) > 2 else 300
rom = open(ROM, 'rb').read(); rng = random.Random(5)
class Wire:
    def __init__(s, g): s.g = g; s.n = g.m.tx0n
    def write(s, b): s.g.send0(b)
    def read(s, sec): s.g.go(sec); o = s.g.tx0(s.n); s.n = s.g.m.tx0n; return o

# 1. energy windows, all of them (the routine is found by its first bytes, because 5.15 has it elsewhere)
at = rom.find(open(FW, 'rb').read()[0x4AF6:0x4B12]); assert at > 0
g = GR130(rom=ROM); g.go(8); wrong = []
for e in range(10, 3201):
    g.call(at, {6: e >> 8, 7: e & 255}); real = struct.unpack('>h', g.x(0x1F6B, 2))[0], struct.unpack('>h', g.x(0x1F42, 2))[0]
    if real != L.window(e): wrong.append((e, real, L.window(e)))
print('energy windows: 3191 compared,', len(wrong), 'wrong', wrong[:5]); assert not wrong

# 2. identification. The peak search is replaced by nothing, so that the test can put its own peaks into the memory
b = bytearray(rom); far = 0x1110F if rom == open(FW, 'rb').read() else None
for a in ([far] if far else [i for i in range(0x11000, 0x11200) if rom[i:i + 6] == open(FW, 'rb').read()[0x1110F:0x11115]]): b[a] = 0x22
g = GR130(rom=bytes(b)); g.go(8); g.sources = {'Cs-137': 300}; g.choose('ANALYSIS'); g.go(1)
if 'TIMEOUT' in ' '.join(g.screen()): g.long()
g.go(75)
def firmware(lib, peaks):
    g.xset(0xE000, F.pack_library(lib)); peaks = sorted(peaks); g.xset(3, bytes([len(peaks)]))
    for i, (e, a) in enumerate(peaks): g.xset(0x1259 + 4 * i, struct.pack('<f', e)); g.xset(0x12F9 + 4 * i, struct.pack('<f', a))
    g.xset(USED, bytes(20)); g.xset(4, b'\0'); g.choose('NUCLIDE'); g.go(1.5); o = []
    for k in range(g.x(4)[0]):
        q = g.x(0x3DB4 + k)[0]; r = struct.unpack('>H', g.x(0x21C6 + 2 * q, 2))[0]; o.append((None if r == 0xFF else (r - 17) // 20, struct.unpack('<f', g.x(0x2134 + 4 * q, 4))[0]))
    for _ in range(9):
        t = ' '.join(g.screen())
        if 'SEE SPECTRUM' in t: return o
        if 'NO NUCLIDES' in t: g.long()
        else:
            for _ in range(8):
                if g.selected() in ('RETURN', '-MORE-'): break
                g.key(DOWN)
            g.long()
    raise RuntimeError('lost in the menus: ' + t)
USED = next(int(l.split()[0][2:], 16) for l in open(H + '/../Boards/87020-cpu/GR130-V5V16F/listings/names.txt') if l.split()[1:2] == ['peak_used'])
factory = L.load(ROM); bad = 0; found = 0
for t in range(TRIALS):
    if t % 3: lib = factory
    else: lib = dict(name='TEST', nuclides=[(lambda n: dict(name='N%d' % i, need=rng.randint(1, 3), first=rng.randint(1, 5), lines=[rng.choice((1, 1, 1, -1)) * rng.choice((60, 81, 122, 186, 239, 300, 356, 511, 583, 609, 662, 911, 1173, 1332, 1461, 2000, 2615)) for _ in range(n)]))(rng.randint(1, 5)) for i in range(rng.randint(1, 30))])
    pool = [abs(v) for n in lib['nuclides'] for v in n['lines']]
    peaks = [(round(rng.choice(pool) * rng.uniform(.95, 1.05), 1), float(rng.randint(100, 9999))) for _ in range(rng.randint(1, 9))]
    if len({p[0] for p in peaks}) < len(peaks): continue
    real, mine = firmware(lib, peaks), L.identify(lib, peaks, old=rom[0xFF50:0xFF60].split()[0] < b'516'); found += sum(x[0] is not None for x in real)
    if real != mine: bad += 1; print('DIFFERENT', peaks, real, mine) if bad < 4 else None
print('identification: %d random cases, %d nuclides named, %d different' % (TRIALS, found, bad)); assert not bad

# 3. files, and the upload
with tempfile.TemporaryDirectory() as tmp:
    for ext in '.lib', '.json', '.csv', '.bin': L.save(tmp + '/x' + ext, factory); assert L.load(tmp + '/x' + ext)['nuclides'] == factory['nuclides'], ext
print('files: .lib .json .csv .bin all come back equal')
g = GR130(rom=ROM); g.go(8); new = dict(name='MY LIBRARY', nuclides=[factory['nuclides'][k] for k in range(5, 8)]); L.add(new, 'Na-22', '2/2', ['511', '=1275'])
most = dict(name='FULL', nuclides=[dict(name='X%d' % i, need=1, first=1, lines=[100 + i]) for i in range(L.MOST)])
for lib in new, most:
    g.choose('MAINT'); g.choose('REMOTE'); w = R.Remote(Wire(g)); L.upload(w, lib, out=lambda *a: None, ask=None); d = F.pack_library(lib); assert g.x(0xE000, len(d)) == d
    w.p.write(b'R'); g.go(3); g.choose('MAINT') if 'LIBRARY' not in ' '.join(g.screen()) else None; g.choose('LIBRARY'); g.go(1); s = ' '.join(g.screen()); assert lib['name'] in s and lib['nuclides'][0]['name'] in s, s
    print('upload: %d nuclides, seen on the screen of the instrument' % len(lib['nuclides']))
    while 'REMOTE' not in ' '.join(g.screen()) and 'SURVEY' not in ' '.join(g.screen()): g.long()
    if 'SURVEY' not in ' '.join(g.screen()): g.choose('MAIN')
for n in 0, 6:
    try: L.upload(None, dict(name='BAD', nuclides=[dict(name='X', need=n, first=1, lines=[100])]), out=lambda *a: None, ask=None); raise SystemExit('a bad library was not refused')
    except ValueError: pass
print('all library tests pass')
