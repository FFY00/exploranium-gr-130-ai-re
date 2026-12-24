#!/usr/bin/env python3
"""Give real GR-130 spectra to the real firmware and show the peaks and nuclides it finds.

real_spectra.py [PROGRAM.bin]      default: version 5.16F of unit 1475

real_spectra.json holds two spectra from the sample data inside SpecView 4.0 (serial 9849, 1998, 3 MeV range)
and nine from the report NRC ML050330404 (serial 9955, 2004, 1.5 MeV range). "shown" is what the real
instrument displayed, as the operators wrote it down.
The counts are real. How they are spread over the seconds is random, because that is not known.
"""
import json, os, random, struct, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from gr130 import GR130

ROM = os.path.join(HERE, '../../../../Firmware/GR130-87020-U3-5V16F-1475.bin')

def run(rom, spec, picture=None):
    """returns (counts equal in memory, lines of PEAKS, lines of NUCL IDENT)"""
    d = bytearray(open(rom, 'rb').read()); d[0xFF70:0xFF7C] = struct.pack('<3f', *spec['energy'])   # energy calibration of that unit
    with tempfile.TemporaryDirectory() as tmp:
        p = os.path.join(tmp, 'rom.bin'); open(p, 'wb').write(d); g = GR130(rom=p)
        g.go(8); sec = spec['seconds']; r3 = spec.get('range', 3) == 3; g.range3 = int(r3)
        g.xset(0xFE01, struct.pack('>H', sec)); g.xset(0xFE04, bytes([r3]))                          # time and range
        for bank in 0, 1: g.xset(0x1F3B, bytes([r3]), bank)
        if 'width' in spec:                                                                          # peak width of the last stabilization, %
            for a in 0x13D9, 0x13DD: g.xset(a, struct.pack('<f', 25.729 * spec['width']), 1)
        rng = random.Random(1); blocks = [[0] * 256 for _ in range(sec)]
        for ch, n in enumerate(spec['counts']):
            for _ in range(n): blocks[rng.randrange(sec)][ch] += 1
        old = g.slave; sent = [0]
        def slave(s, c):
            if chr(c) != 'M': return (old or GR130.command)(s, c) if old else GR130.command(s, c)
            b = blocks[sent[0] - 1] if 0 < sent[0] <= sec else [0] * 256; sent[0] += 1               # the program throws the first block away
            z = struct.pack('>BHHI', 0, 0, 1000, 0) + struct.pack('>256H', *b); x = 0x2A
            for v in z: x ^= v
            s.m.rx1next = s.m.cyc + 400; s.send1(z + bytes([x]))
        g.slave = slave
        text = lambda: [l.strip() for l in g.screen() if l.strip()]
        g.choose('ANALYSIS'); g.go(1)
        if 'TIMEOUT' in ' '.join(text()): g.long()
        g.go(sec + 15); want = struct.pack('>254H', *spec['counts'][2:])
        same = any(g.x(q, 508, b) == want for b in (0, 1) for q in range(16)); found = {}
        for menu in 'PEAK', 'NUCL':
            for _ in range(4):
                if any('PEAK ANALYSIS' in l for l in text()): break
                g.long(2)
            g.choose(menu); g.go(4); found[menu] = []
            for page in range(4):
                t = text(); found[menu] += [l for l in t if any(c.isdigit() for c in l)]
                if picture: g.png('%s-%s%d.png' % (picture, menu, page), 3)
                if 'more' not in ' '.join(t): break
                g.long(2)
            g.long(2)
        return same, found['PEAK'], found['NUCL']

if __name__ == '__main__':
    rom = sys.argv[1] if len(sys.argv) > 1 else ROM
    for s in json.load(open(os.path.join(HERE, 'real_spectra.json'))):
        same, peaks, nuclides = run(rom, s)
        print('\n%s, %s, %d s, %d counts%s' % (s['unit'], s['name'], s['seconds'], sum(s['counts']), '' if same else '  (WARNING: memory differs)'))
        if 'shown' in s: print('  the real instrument showed: ' + s['shown'])
        print('  peaks (keV, width %, area):'); [print('    ', l) for l in peaks]
        print('  nuclides (area):'); [print('    ', l) for l in nuclides]
