#!/usr/bin/env python3
"""Manage nuclide libraries of the GR-130: look, edit, check, try out, and send. The guide is README.md beside this file.
Tested with the real firmware in the emulator, never on a real instrument.

  gr130_library.py show LIB                       list it
  gr130_library.py check LIB                      find entries that cannot work, or that hide others
  gr130_library.py try LIB 662 1173:500 ...       what would the instrument say to these peaks? (keV, or keV:area)
  gr130_library.py diff LIB LIB                   what is different
  gr130_library.py convert LIB NEW                to another file format
  gr130_library.py new NEW "NAME"                 an empty library
  gr130_library.py add LIB NAME NEED/FIRST LINE...  add at the end. NEED of the FIRST lines must be found. Write must-have lines as =609
  gr130_library.py remove LIB NAME[#2]            #2 is the second entry with that name
  gr130_library.py move LIB NAME[#2] POSITION     1 is the top. The order matters
  gr130_library.py merge LIB LIB NEW              the first one, then what only the second one has
  gr130_library.py upload PORT LIB [--yes]        REPLACES the library in the instrument

LIB can be .lib (SpecView text), .json, .csv, or .bin: a library, a dump of the program chip, or of the memory chip.
add, remove and move change the file itself and keep the old one as FILE.bak"""
import csv, io, json, os, re, shutil, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(H, '../Communication/serial-port'))
import gr130_format as F, gr130_remote as R
MOST = 203            # E000 + 17 + 20 n + 1 must stay below F000, where the program builds its result list

def window(e):
    """keV, both ends included, as the firmware calculates them (04AF6)"""
    e = abs(e); half = e * (.15 if e < 100 else .04 if e < 300 else .03); hi = int(e + half + 1e-6)
    return int(e - half + 1e-6), hi + (int(half + 1e-6) if e >= 2000 else 0)
def find_in_dump(b):
    """library inside a dump: the first place with a name and at least three good entries"""
    def entry(p): return 1 <= b[p] <= 5 and b[p] <= b[p + 1] <= 5 and b[p + 19] == 0 and 65 <= b[p + 12] <= 90 and (b[p + 2] | b[p + 3])
    for p in ([0x1E000] if b[0x12100:0x1210B] == b'LUCINKAX206' else []) + list(range(len(b) - 80)):
        if b[p + 16] == 0 and all(32 <= c < 127 for c in b[p:p + 16]) and all(entry(p + 17 + 20 * i) for i in range(3)): return b[p:p + 17 + 20 * MOST + 1]
    raise ValueError('no nuclide library found in this file')
def load(path):
    if path.endswith('.bin'):
        b = open(path, 'rb').read(); r = F.library(find_in_dump(b) if len(b) > 0x1000 else b)
    else:
        t = open(path, encoding='latin1', newline='').read()
        if path.endswith('.json'): r = json.loads(t)
        elif path.endswith('.csv'):
            w = list(csv.reader(io.StringIO(t))); r = dict(name=w[0][1], nuclides=[dict(name=x[0], need=int(x[1]), first=int(x[2]), lines=[int(v) for v in x[3:8] if v.strip() and int(v)]) for x in w[2:] if x])
        else: r = R.specview_library(t)
    r['nuclides'] = [dict(name=n['name'], need=n['need'], first=n['first'], lines=list(n['lines'])) for n in r['nuclides']]; return r
def text(r, kind):
    if kind == '.json': return '{"name": %s,\n "nuclides": [\n  %s\n]}\n' % (json.dumps(r['name']), ',\n  '.join(json.dumps(n) for n in r['nuclides']))
    if kind == '.csv':
        o = io.StringIO(); w = csv.writer(o); w.writerow(['Library', r['name']]); w.writerow('nuclide,needed,of the first,keV 1,keV 2,keV 3,keV 4,keV 5'.split(','))
        for n in r['nuclides']: w.writerow([n['name'], n['need'], n['first']] + n['lines'])
        return o.getvalue()
    for n in r['nuclides']:
        if ' ' in n['name']: raise ValueError('a SpecView file cannot hold the space in "%s"' % n['name'])
    return '\r\n'.join([r['name']] + ['%d %d %s %s' % (n['need'], n['first'], ' '.join(map(str, (n['lines'] + [0] * 5)[:5])), n['name']) for n in r['nuclides']] + ['END', ''])
def save(path, r, replace=False):
    ext = os.path.splitext(path)[1]
    if ext not in ('.lib', '.json', '.csv', '.bin'): raise ValueError('the name must end with .lib, .json, .csv or .bin')
    d = F.pack_library(r) if ext == '.bin' else text(r, ext).encode('latin1')
    if replace and os.path.exists(path): shutil.copyfile(path, path + '.bak')
    with open(path, 'wb' if replace else 'xb') as f: f.write(d)
def label(r, i):
    n = r['nuclides'][i]['name']; same = [k for k, x in enumerate(r['nuclides']) if x['name'] == n]
    return n if len(same) == 1 else '%s#%d' % (n, same.index(i) + 1)
def show(r, out=print):
    out('%s, %d nuclides' % (r['name'], len(r['nuclides'])))
    for i, n in enumerate(r['nuclides']):
        out('%3d  %-9s %d of the first %d:  %s' % (i + 1, label(r, i), n['need'], n['first'], '  '.join(('%d' if v > 0 else '%d must') % abs(v) for v in n['lines'])))
def check(r):
    """(errors, warnings). Errors: the firmware would misbehave, or the entry can never be found"""
    bad, warn = [], []; N = r['nuclides']
    if not N: bad.append('the library is empty')
    if len(N) > MOST: bad.append('%d nuclides. More than %d run into memory that the program uses for the result list' % (len(N), MOST))
    if len(r['name']) > 16: warn.append('the library name is cut after 16 letters')
    for i, n in enumerate(N):
        t = 'line %d, %s: ' % (i + 1, label(r, i)); L = n['lines']
        try: n['name'].encode('ascii')
        except UnicodeEncodeError: bad.append(t + 'the name has a letter that the screen cannot show')
        if not 1 <= len(n['name']) <= 7: bad.append(t + 'the name must have 1 to 7 letters')
        if not 1 <= len(L) <= 5: bad.append(t + 'needs 1 to 5 lines'); continue
        if any(not isinstance(v, int) or not 10 <= abs(v) <= 3200 for v in L): bad.append(t + 'energies must be whole keV from 10 to 3200'); continue
        if n['need'] < 1: bad.append(t + 'with 0 lines needed it is always "found", and the result list can overflow'); continue
        if n['need'] > min(n['first'], len(L)): bad.append(t + 'needs %d lines, but only %d count. It can never be found' % (n['need'], min(n['first'], len(L)))); continue
        if n['first'] > len(L): warn.append(t + '"of the first %d", but it has only %d lines. Harmless' % (n['first'], len(L)))
        must = [abs(v) for v in L if v < 0]
        if len(must) > 1: warn.append(t + 'several must-have lines, and the program only obeys the last one (%d)' % must[-1])
        w = [window(v) for v in L]
        for a in range(len(L)):
            for b in range(a):
                if w[a][0] <= w[b][1] and w[b][0] <= w[a][1]: warn.append(t + '%d and %d keV are so close that ONE peak can count for both' % (abs(L[b]), abs(L[a])))
        low = [abs(v) <= 1480 for v in L]                    # lines that the 1.5 MeV range can show
        if sum(low[:n['first']]) < n['need'] or (must and must[-1] > 1480): warn.append(t + 'can only be found in the 3 MeV range')
        for k in range(i):                                   # does an earlier entry take this one's peaks?
            peaks = [(float(abs(v)), 1.) for v in L]; ans = identify(dict(name='', nuclides=[N[k], n]), peaks)
            if n['name'] != N[k]['name'] and ans and all(x[0] != 1 for x in ans): warn.append(t + 'a perfect %s spectrum is shown as %s, which comes earlier and takes its peaks' % (n['name'], label(r, k)))
    return bad, warn
def identify(r, peaks, old=False):
    """what NUCLIDE IDENT does with these peaks (energy, area), copied from the firmware (02D50).
    old=True: version 5.15, which has a mistake here (it clears the wrong place of its list of matches).
    Returns [(number in the library or None for N.I., area)], largest area first"""
    peaks = sorted(peaks); used = [False] * len(peaks); found = []
    for no, n in enumerate(r['nuclides']):
        hits = []; good = 0; must = True
        for j, v in enumerate(n['lines'][:5]):
            if v == 0: break
            lo, hi = window(v)
            if v < 0: must = False
            for i, (e, a) in enumerate(peaks):
                if used[i]: continue
                if old and good < len(hits): hits[good] = 0
                if lo <= e <= hi:
                    if v < 0: must = True
                    hits.append(i); good += j < n['first']; break
        if good >= n['need'] and must:
            for i in hits: used[i] = True
            found.append((no, sum(peaks[i][1] for i in hits)))        # a peak that counted twice is added twice, as in the firmware
    rest = sum(a for u, (e, a) in zip(used, peaks) if not u)
    if rest: found.append((None, rest))
    return sorted(found, key=lambda x: -x[1])
def index(r, name):
    n, _, k = name.partition('#'); same = [i for i, x in enumerate(r['nuclides']) if x['name'].lower() == n.lower()]
    if not same: raise ValueError('%s is not in the library' % n)
    if len(same) > 1 and not k: raise ValueError('%s is there %d times, write %s#1 or %s#2' % (n, len(same), n, n))
    if k and not 1 <= int(k) <= len(same): raise ValueError('there is no %s' % name)
    return same[int(k or 1) - 1]
def add(r, name, rule, lines):
    need, first = map(int, rule.split('/')); r['nuclides'].append(dict(name=name, need=need, first=first, lines=[-int(v[1:]) if v[0] == '=' else int(v) for v in lines]))
def report(r, out=print):
    bad, warn = check(r); [out('ERROR    ' + x) for x in bad]; [out('warning  ' + x) for x in warn]
    out('%d errors, %d warnings' % (len(bad), len(warn))); return not bad
def upload(remote, r, out=print, ask=input):
    if not report(r, out): raise ValueError('not sent')
    out('\n"%s" with %d nuclides will REPLACE the library in the instrument. The old one cannot be read out over the serial port.\nMAINTENANCE > DEFAULT brings back the factory library, but it also erases stored data.' % (r['name'], len(r['nuclides'])))
    if ask is not None and ask('Send it? Type yes: ').strip().lower() != 'yes': out('Nothing sent.'); return False
    remote.connect(); remote.library(F.pack_library(r)); out('Accepted, and the checksum agrees. Look at MAINTENANCE > LIBRARY.'); return True
def main(a):
    if len(a) < 3: sys.exit(__doc__)
    c, v = a[1], a[2:]
    if c == 'show': show(load(v[0]))
    elif c == 'check': sys.exit(0 if report(load(v[0])) else 1)
    elif c == 'try' and len(v) > 1:
        r = load(v[0]); p = [(float(x.split(':')[0]), float((x.split(':') + ['1000'])[1])) for x in v[1:]]
        for no, area in identify(r, p): print('%-8s %8.0f' % ('N.I.' if no is None else label(r, no), area))
    elif c == 'diff' and len(v) == 2:
        A, B = load(v[0]), load(v[1]); key = lambda r: {label(r, i): (i + 1, n['need'], n['first'], n['lines']) for i, n in enumerate(r['nuclides'])}; x, y = key(A), key(B); same = 0
        for k in list(x) + [k for k in y if k not in x]:
            if k not in y: print('only in the first:   %-9s %s of %s %s' % ((k,) + x[k][1:]))
            elif k not in x: print('only in the second:  %-9s %s of %s %s' % ((k,) + y[k][1:]))
            elif x[k][1:] != y[k][1:]: print('different:           %-9s %s of %s %s  ->  %s of %s %s' % ((k,) + x[k][1:] + y[k][1:]))
            else: same += 1
        o = [k for k in x if k in y]; print('%d the same%s' % (same, '' if o == [k for k in y if k in x] else ', but the order differs'))
    elif c == 'convert' and len(v) == 2: save(v[1], load(v[0]))
    elif c == 'new' and len(v) == 2: save(v[0], dict(name=v[1], nuclides=[]))
    elif c == 'merge' and len(v) == 3:
        A, B = load(v[0]), load(v[1]); have = {n['name'] for n in A['nuclides']}; A['nuclides'] += [n for n in B['nuclides'] if n['name'] not in have]; save(v[2], A); report(A)
    elif c in ('add', 'remove', 'move') and len(v) > 1:
        if v[0].endswith('.bin'): raise ValueError('convert it to .lib, .csv or .json first')
        r = load(v[0])
        if c == 'add': add(r, v[1], v[2], v[3:])
        elif c == 'remove': r['nuclides'].pop(index(r, v[1]))
        else: n = r['nuclides'].pop(index(r, v[1])); r['nuclides'].insert(int(v[2]) - 1, n)
        save(v[0], r, replace=True); report(r)
    elif c == 'upload' and len(v) > 1: upload(R.Remote(R.Port(v[0])), load(v[1]), ask=None if '--yes' in v else input)
    else: sys.exit(__doc__)
if __name__ == '__main__':
    try: main(sys.argv)
    except (ValueError, OSError, TimeoutError, IndexError) as e: sys.exit('Error: %s' % e)
