#!/usr/bin/env python3
"""Shows what a receiver of the wrong polarity makes of GR-130 data, and proves that the rebuilt spectra belong to the received bytes.

  python3 check.py             compare rebuilt/ with received/
  python3 check.py 6d7dff00    which survey values (cps) give these four received bytes"""
import os, sys
H = os.path.dirname(os.path.abspath(__file__))

def inverted(data):
    """what arrives when 8N1 data is received upside down"""
    line = [0] * 5
    for b in data: line += [1] + [1 - (b >> k & 1) for k in range(8)] + [0]          # start bit, data, stop bit, all inverted
    line += [0] * 30; out = []; i = 1
    while i + 9 < len(line):
        if line[i] == 0 and line[i - 1] == 1: out.append(sum(line[i + 1 + k] << k for k in range(8))); i += 10     # a falling edge starts a byte
        else: i += 1
    return bytes(out)
def split(d):
    s = [i for i in range(len(d)) if d[i:i + 4] == b'\xa9' * 4]; return [d[a:b] for a, b in zip(s, s[1:] + [len(d)])]
if __name__ == '__main__':
    if len(sys.argv) > 1: want = bytes.fromhex(sys.argv[1]); print([v for v in range(5000) if inverted(v.to_bytes(4, 'little')) == want]); sys.exit()
    read = lambda n: open(H + '/' + n, 'rb').read(); good = 0
    for new, old in (('cs137-near-2024-07-26.bin', ['Cs-137.bin']), ('cs137-2024-07-27.bin', ['Cs-137-2.bin', 'Cs-137-continuous-3-readings.bin']), ('cs137-hour-2024-07-27.bin', ['Cs-137-continuous-multiple-readings.bin'])):
        b = read('rebuilt/' + new); a = [r for o in old for r in split(read('received/' + o))]; assert len(b) == 560 * len(a)
        for i, r in enumerate(a): assert inverted(b[560 * i:560 * i + 560]).rstrip(b'\0') == r.rstrip(b'\0'), (new, i); good += 1
    print(good, 'spectra: the rebuilt record gives exactly the received bytes')
