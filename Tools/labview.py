#!/usr/bin/env python3
"""Unpack a program built with LabVIEW 5 to 7: labview.py PROGRAM.EXE OUT_DIR

A built program holds a LabVIEW resource file ("RSRC"). Its CPRF resources are packed VIs:
  u32 size (high byte first), one bit for each byte (lowest bit first, 1 = not zero), then only the non-zero bytes.
The unpacked result is nearly always an RSRC file again (one is a menu). Every resource is written as OUT_DIR/<vi>/<type>_<n>.
"""
import os, struct, sys

def resources(b):
    """list of (type, number, name, data) of the RSRC file at the start of b"""
    info, isize, data, _ = struct.unpack('>4I', b[16:32])
    types, names = struct.unpack('>2I', b[info + 44:info + 52])
    t = info + types; out = []
    for i in range(struct.unpack('>I', b[t:t + 4])[0] + 1):
        q = t + 4 + 12 * i; kind = b[q:q + 4].decode('latin1').strip(); count, off = struct.unpack('>2I', b[q + 4:q + 12])
        for k in range(count + 1):
            num, nm, _, d, _ = struct.unpack('>iIIII', b[t + off + 20 * k:t + off + 20 * k + 20])
            n, = struct.unpack('>I', b[data + d:data + d + 4]); z = info + names + nm
            name = b[z + 1:z + 1 + b[z]].decode('latin1') if nm != 0xFFFFFFFF else ''
            out.append((kind, num, name, b[data + d + 4:data + d + 4 + n]))
    return out

def unpack(d):
    n, = struct.unpack('>I', d[:4]); p = 4 + (n + 7) // 8; o = bytearray(n)
    for i in range(n):
        if d[4 + i // 8] >> (i & 7) & 1: o[i] = d[p]; p += 1
    if p != len(d): raise ValueError('CPRF length does not fit')
    return bytes(o)

def files(d):
    p = d.find(b'RSRC\r\n')
    while p >= 0:
        info, isize = struct.unpack('>2I', d[p + 16:p + 24]); end = p + info + isize
        if info < len(d) and end <= len(d) and d[p + info:p + info + 4] == b'RSRC': yield d[p:end]; p = d.find(b'RSRC\r\n', end)
        else: p = d.find(b'RSRC\r\n', p + 4)

def main():
    src, out = sys.argv[1:3]; n = 0
    for blob in files(open(src, 'rb').read()):
        todo = [blob]
        while todo:
            r = resources(todo.pop(0)); name = next((x[2] for x in r if x[2]), 'x')
            folder = os.path.join(out, '%03d_%s' % (n, ''.join(c if c.isalnum() or c in ' ._-' else '_' for c in name))); os.makedirs(folder, exist_ok=True); n += 1
            print(folder, len(r), 'resources')
            for i, (kind, num, _, data) in enumerate(r):
                if kind == 'CPRF': data = unpack(data)
                if data[:4] == b'RSRC': todo.append(data)
                else: open(os.path.join(folder, '%s_%d' % (''.join(c if c.isalnum() else '_' for c in kind), i)), 'wb').write(data)

if __name__ == '__main__': main()
