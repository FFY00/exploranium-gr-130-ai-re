#!/usr/bin/env python3
"""Unpack InstallShield archives.

installshield.py 3 OUT_DIR _SETUP.1 [_SETUP.2 ...]            InstallShield 3
installshield.py 5 OUT_DIR data1.cab [data2.cab ...]          InstallShield 5 (data1.cab also holds the list of files)
"""
import os, re, struct, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from blast import blast

def v3(vols):
    d = vols[-1]; end = [struct.unpack('<I', v[41:45])[0] for v in vols]
    # directory: size, packed size, offset, date and time, attributes, entry length, volume, name length, name
    for m in re.finditer(rb'(?s)(....)(....)(....)(....) \x00\x00\x00(.)\x00\x00(.)\x00(.)(.)', d):
        n = m[8][0]; name = d[m.end():m.end() + n]
        if not n or d[m.end() + n] or not re.fullmatch(rb'[ -~]+', name) or m[5][0] != n + 43: continue
        size, packed, p = (struct.unpack('<I', m[i])[0] for i in (1, 2, 3)); v = max(m[7][0] - 1, 0); b = b''
        while len(b) < packed and v < len(vols):       # a file can go on in the next volume, after its 255 byte header
            stop = end[v] if p < end[v] <= len(vols[v]) else len(vols[v])
            b += vols[v][p:min(p + packed - len(b), stop)]; v += 1; p = 255
        yield name.decode(), size, blast(b)[0]

def v5(vols):
    h = vols[0]; U = lambda b, o: struct.unpack('<I', b[o:o + 4])[0]
    D = U(h, 12); ft = D + U(h, D + 0x0C); nd = U(h, D + 0x1C); nf = U(h, D + 0x28); off = [U(h, ft + 4 * i) for i in range(nd + nf)]
    text = lambda o: h[ft + o:h.index(0, ft + o)].decode('latin1')
    for i in range(nf):
        p = ft + off[nd + i]; no, di = struct.unpack('<2I', h[p:p + 8]); fl, size, packed = struct.unpack('<HII', h[p + 8:p + 18]); start = U(h, p + 38)
        if fl & 8 or not size: continue
        b = b''
        for v in vols:
            _, _, first, last, fo, _, fc, lo, _, lc = struct.unpack('<10I', v[20:60])
            if not first <= i <= last: continue
            if i == last != nf - 1 and 0 < lc < packed and i != first: b += v[lo:lo + lc]
            elif i == first and b: b += v[fo:fo + fc]
            elif not b: b += v[start:start + packed]
        r = b''; k = 0
        while fl & 4 and k + 2 <= len(b) and len(r) < size:
            n, = struct.unpack('<H', b[k:k + 2]); r += zlib.decompressobj(-15).decompress(b[k + 2:k + 2 + n]); k += 2 + n
        yield (text(off[di]) + '_' if di < nd else '') + text(no), size, r if fl & 4 else b[:size]

if __name__ == '__main__':
    if len(sys.argv) < 4 or sys.argv[1] not in '35': sys.exit(__doc__)
    out = sys.argv[2]; os.makedirs(out, exist_ok=True)
    for name, size, data in (v3 if sys.argv[1] == '3' else v5)([open(f, 'rb').read() for f in sys.argv[3:]]):
        print('ok ' if len(data) == size else 'BAD', size, name); open(os.path.join(out, re.sub(r'[\\/]', '_', name).lstrip('._')), 'wb').write(data)
