#!/usr/bin/env python3
"""Check and set the calibration of a GR-130. The guide is README.md beside this file. Python only, Linux and macOS.
Tested with the real firmware in the emulator and with spectra of real units, never on a real instrument.

Only reading:
  gr130_calibrate.py check DATA SOURCE...            is the unit in order? compares the peaks with the source's true energies
  gr130_calibrate.py monitor PORT                    live gain, for turning P4 (needs the hidden service mode, see the guide)
  gr130_calibrate.py backup PORT SAVED.json          save all settings and the calibration

Working on files only:
  gr130_calibrate.py energy SAVED.json NEW.json DATA=SOURCE[,SOURCE] ...    new energy calibration from your spectra
  gr130_calibrate.py dose SAVED.json NEW.json SHOWN TRUE                    new dose correction
  gr130_calibrate.py show SAVED.json                                        print the calibration in a file
  gr130_calibrate.py chip OLD.bin NEW.json NEW.bin                          put the constants into a copy of the program chip's contents

Changes the instrument (asks first, saves the old values, reads back and compares):
  gr130_calibrate.py write PORT NEW.json [--yes]

DATA is a capture with one or more spectra. SOURCE is a name from this list, or an energy in keV:
  """
import json, math, os, re, struct, sys, time
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(H, '../Communication/serial-port'))
import gr130_format as F, gr130_remote as R

# lines that stand alone in a NaI spectrum, keV
SOURCES = {'Cs-137': [661.7], 'Co-60': [1173.2, 1332.5], 'K-40': [1460.8], 'Am-241': [59.5], 'Na-22': [511.0, 1274.5],
           'Mn-54': [834.8], 'Zn-65': [1115.5], 'Th-232': [2614.5], 'Ra-226': [609.3, 1764.5]}
__doc__ += ', '.join(SOURCES)
CAL = ['e0', 'e1', 'e2', 'nai_constant', 'dose_factor', 'gm_c0', 'gm_c1', 'gm_c2', 'gm_c3']
TYPICAL = -5.0, 11.8, .0057       # keV from channel, middle of the units that are known
CS = 55.0            # the stabilization always puts Cs-137 here (channel of the 3 MeV range, 110 in the 1.5 MeV range)

def solve(a, b):
    """linear equations, Gauss elimination"""
    n = len(b); m = [list(r) + [v] for r, v in zip(a, b)]
    for i in range(n):
        p = max(range(i, n), key=lambda k: abs(m[k][i])); m[i], m[p] = m[p], m[i]
        if abs(m[i][i]) < 1e-30: raise ValueError('no solution')
        for k in range(n):
            if k != i:
                f = m[k][i] / m[i][i]; m[k] = [x - f * y for x, y in zip(m[k], m[i])]
    return [m[i][n] / m[i][i] for i in range(n)]
def least_squares(rows, y, w):
    n = len(rows[0])
    a = [[sum(q * r[i] * r[j] for r, q in zip(rows, w)) for j in range(n)] for i in range(n)]
    return solve(a, [sum(q * r[i] * v for r, v, q in zip(rows, y, w)) for i in range(n)]), a
def kev(e, c): return e[0] + e[1] * c + e[2] * c * c

def find_peak(h, counts, energy):
    """fit a bell curve on a sloping line near this energy. Channels are the program's own."""
    k = 1 if h['range'][0] == '3' else 2                      # channels of this spectrum for each 3 MeV channel
    if not kev(TYPICAL, 250 / k) > energy > 0: raise ValueError('%.1f keV is outside the %s range' % (energy, h['range']))
    # where to look: not from the unit's own calibration, which may be wrong, but from the place of Cs-137 after stabilization
    guess = min(range(4, 254), key=lambda c: abs(kev(TYPICAL, c / k * CS * k / (h['peak'] or CS * k)) - energy))
    rel = .01 * (h['fwhm'] if 4 < h['fwhm'] < 15 else 7.5) * math.sqrt(662 / energy); near = max(3, .06 * guess)
    smooth = lambda c: sum(counts[c - 1:c + 2])
    lo, hi = max(4, int(guess - near)), min(251, int(guess + near) + 1)
    slope = lambda c: smooth(c) - (smooth(max(3, lo - 2)) * (hi + 2 - c) + smooth(min(252, hi + 2)) * (c - lo + 2)) / (hi - lo + 4)
    c0 = float(max(range(lo, hi + 1), key=slope)); s = max(.9, rel * c0 / 2.355); area = None
    for _ in range(40):
        a, b = max(3, round(c0 - 2.2 * s)), min(253, round(c0 + 2.6 * s)); xs = list(range(a, b + 1))
        if len(xs) < 5: raise ValueError('the peak at %.1f keV is at the edge of the spectrum' % energy)
        if area is None: base = [min(counts[a], counts[b]), 0.]; area = max(1., counts[round(c0)] - base[0])
        g = [math.exp(-.5 * ((x - c0) / s) ** 2) for x in xs]
        rows = [[1, x - c0, q, area * q * (x - c0) / s ** 2, area * q * (x - c0) ** 2 / s ** 3] for x, q in zip(xs, g)]
        w = [1 / max(1, counts[x]) for x in xs]; rest = [counts[x] - base[0] - base[1] * (x - c0) - area * q for x, q in zip(xs, g)]
        d, m = least_squares(rows, rest, w)
        base = [base[0] + d[0], base[1] + d[1]]; area += d[2]; c0 += max(-1, min(1, d[3])); s = min(max(.5, s + max(-.5, min(.5, d[4]))), 25)
        if abs(d[3]) < 1e-4 and abs(d[4]) < 1e-4: break
    net = area * s * 2.5066; err = math.sqrt(max(0, solve(m, [0, 0, 0, 1, 0])[3])); gross = sum(counts[x] for x in xs)
    if area <= 0 or not lo - 2 <= c0 <= hi + 2 or net < 5 * math.sqrt(gross): raise ValueError('no clear peak near %.1f keV' % energy)
    slope_kev = h['energy'][1] + 2 * h['energy'][2] * c0 / k; at = kev(h['energy'], c0 / k)
    p = dict(true=energy, ch=c0 / k, err=err / k, area=net, shown=at, width=100 * 2.355 * s / k * slope_kev / energy, expected=100 * rel)
    if any(not math.isfinite(v) for v in p.values()): raise ValueError('no clear peak near %.1f keV' % energy)
    p['odd'] = not .7 < p['width'] / p['expected'] < 1.4
    return p
def energies(names):
    o = []
    for n in names:
        if re.fullmatch(r'[\d.]+', n): o.append(float(n)); continue
        k = {x.lower().replace('-', ''): x for x in SOURCES}.get(n.lower().replace('-', ''))
        if not k: sys.exit('Unknown source %s. Known: %s, or give an energy in keV.' % (n, ', '.join(SOURCES)))
        o += SOURCES[k]
    return o
def spectra(path):
    r = [(h, c['counts']) for h, c, ok in F.records(open(path, 'rb').read()) if h['type'] == 'A' and ok]
    if not r: sys.exit('%s: no good spectrum in it. Is it a capture of OUTPUT SPECTRUM or DUMP?' % path)
    return r
def stabilized(h):
    t = CS * (1 if h['range'][0] == '3' else 2)
    if h['peak'] == 0: return 'the unit was never stabilized'
    if abs(h['peak'] - t) > t / 55: return 'the last stabilization ended at channel %.1f instead of %.0f' % (h['peak'], t)
def measure(path, names, out=print):
    pts = []
    for h, counts in spectra(path):
        out('\n%s  serial %d, %s, %d s, gain %d, stabilized at channel %.1f, width %.1f %%' % (h['time'], h['serial'], h['range'], h['seconds'], h['gain'], h['peak'], h['fwhm']))
        if stabilized(h): out('  WARNING: %s. Stabilize and measure again.' % stabilized(h))
        for e in energies(names):
            try: p = find_peak(h, counts, e)
            except ValueError as x: out('  %7.1f keV  %s' % (e, x)); continue
            p['h'] = h; pts.append(p)
            out('  %7.1f keV  shown as %7.1f  (%+5.1f %%)  width %4.1f %%  %6.0f counts%s' % (e, p['shown'], 100 * p['shown'] / e - 100, p['width'], p['area'], '  ODD WIDTH, not a clean single peak' if p['odd'] else ''))
    return pts
def window(e): return 15 if e < 100 else 4 if e < 300 else 3      # % that the firmware allows when it names a nuclide
def check(path, names, out=print):
    pts = measure(path, names, out); bad = []
    if not pts: out('\nNo peak found.'); return False
    for h in {id(p['h']): p['h'] for p in pts}.values():
        if stabilized(h): bad.append(stabilized(h))
        if not 40 < h['gain'] < 215: bad.append('gain %d is near its limits (10 and 250): plan to turn P4' % h['gain'])
        if h['fwhm'] > 9: bad.append('width %.1f %%: the crystal or its coupling may be getting worse' % h['fwhm'])
    for p in pts:
        d = abs(100 * p['shown'] / p['true'] - 100)
        if d > window(p['true']): bad.append('%.1f keV is off by %.1f %%, more than the %d %% allowed for naming a nuclide' % (p['true'], d, window(p['true'])))
        elif d > window(p['true']) / 2: bad.append('%.1f keV is off by %.1f %%, more than half of what is allowed' % (p['true'], d))
    out('\n' + ('Look at this:\n  - ' + '\n  - '.join(dict.fromkeys(bad)) if bad else 'In order: energies, gain and width are fine.')); return not bad
def problems(p):
    """why this calibration must not go into an instrument"""
    e = p['e0'], p['e1'], p['e2']; o = []
    if not all(math.isfinite(p[k]) for k in CAL): return ['not a number']
    if abs(kev(e, CS) - 661.7) > 10: o.append('channel 55 must be about 661.7 keV, because the stabilization puts Cs-137 there. It is %.1f' % kev(e, CS))
    if min(e[1] + 2 * e[2] * c for c in (0, 255)) <= 0: o.append('the energy does not rise with the channel everywhere')
    if not -40 < e[0] < 40 or not 9 < e[1] < 15 or abs(e[2]) > .03: o.append('E0, E1 or E2 is far from any known unit (E0 -12 to 4, E1 11.3 to 12.0, E2 0.003 to 0.012)')
    if not 50 <= p['dose_factor'] <= 200: o.append('the dose correction must be 50 to 200 %')
    if not 10 < p['nai_constant'] < 100: o.append('the NaI constant is normally 35')
    return o
def fit(pts, old, out=print):
    """new E0, E1, E2 from measured peaks. All three only with a low, the Cs-137 and a high energy, otherwise the curve E2 is kept."""
    n = len({round(p['true'], 1) for p in pts})
    if n < 2: raise ValueError('two different energies are needed, better three: low, 662 and high')
    if not any(abs(p['true'] - 661.7) < 1 for p in pts): raise ValueError('a Cs-137 spectrum is needed, it is the fixed point of the stabilization')
    keep = min(p['true'] for p in pts) > 150 or max(p['true'] for p in pts) < 1100; y = [p['true'] - (old['e2'] * p['ch'] ** 2 if keep else 0) for p in pts]
    w = [1 / ((12 * p['err']) ** 2 + (.003 * p['true']) ** 2) for p in pts]             # position error, and 0.3 % for the gain
    e, _ = least_squares([[1, p['ch']] + ([] if keep else [p['ch'] ** 2]) for p in pts], y, w)
    if keep: e.append(old['e2']); out('\nThe curve E2 is kept as it was. To fit it too, add a source below 150 keV (Am-241) and one above 1100 keV.')
    new = dict(old, e0=e[0], e1=e[1], e2=e[2])
    out('\n        old         new'); [out('%s  %9.5f   %9.5f' % (k.upper(), old[k], new[k])) for k in ('e0', 'e1', 'e2')]
    out('\n true keV   with old   with new'); o = old['e0'], old['e1'], old['e2']
    for p in sorted(pts, key=lambda p: p['true']): out('%8.1f   %8.1f   %8.1f' % (p['true'], kev(o, p['ch']), kev(e, p['ch'])))
    lo, hi = min(p['true'] for p in pts), max(p['true'] for p in pts)
    out('\nReliable from about %.0f to %.0f keV. Outside your sources it is a guess.' % (lo, hi))
    far = [p for p in pts if abs(kev(e, p['ch']) / p['true'] - 1) > .01]
    if far: out('WARNING: %s keV still more than 1 %% off. Wrong source name, or not a clean peak?' % ', '.join('%.1f' % p['true'] for p in far))
    return new
def load(path):
    p = json.load(open(path)); F.pack_parameters(p); return p
def save(path, p):
    with open(path, 'x') as f: json.dump(p, f, indent=1)      # never overwrites
def show(p, out=print):
    e = p['e0'], p['e1'], p['e2']
    out('Energy: keV = %.4f + %.5f c + %.7f c²   (c = channel in the 3 MeV range, half the channel in the 1.5 MeV range)' % e)
    out('        channel 55 = %.1f keV (must be about 661.7)' % kev(e, CS)); out('Dose:   correction %d %%, NaI constant %.2f' % (p['dose_factor'], p['nai_constant']))
    out('Geiger: %g, %g, %g, %g' % tuple(p['gm_c%d' % i] for i in range(4))); [out('PROBLEM: ' + x) for x in problems(p)]
def monitor_line(t):
    w = t.split()
    if len(w) != 7: return None
    try: before, a, b, c, ch, width, gain = int(w[0]), *map(int, w[1:4]), float(w[4]), float(w[5]), int(w[6])
    except ValueError: return None
    return dict(ch=ch, width=width, gain=gain, hint='good' if 110 <= gain <= 146 else 'fine' if 60 <= gain <= 200 else 'near its limit, turn P4 a little and wait for two more lines')
def monitor(port, out=print, stop=lambda: False):
    out('On the instrument: STABILIZATION, then one SHORT press LEFT. Cs-137 source on the head. Ctrl-C ends this program,\na short press DOWN ends it on the instrument. The gain should come near 128.\n')
    buf = b''
    while not stop():
        buf += port.read(.5)
        while b'\n' in buf:
            l, buf = buf.split(b'\n', 1); m = monitor_line(l.decode('latin1'))
            if m: out('peak at channel %6.2f   width %4.1f %%   gain %3d  %-26s %s' % (m['ch'], m['width'], m['gain'], '|' + ' ' * (m['gain'] // 10) + '*', m['hint']))
def write(remote, new, backup, out=print, ask=input):
    """change only the calibration values, keep all other settings as they are in the instrument"""
    bad = problems(new)
    if bad: raise ValueError('refused: ' + '; '.join(bad))
    remote.connect(); old = F.parameters(remote.get()); save(backup, old); out('The settings that are in the instrument now are saved in ' + backup)
    want = dict(old, **{k: new[k] for k in CAL}); data = F.pack_parameters(want); diff = [k for k in CAL if F.parameters(data)[k] != old[k]]
    if not diff: out('The instrument has these values already.'); return False
    for k in diff: out('  %-13s %12g  ->  %12g' % (k, old[k], want[k]))
    if ask is not None and ask('Write this to the instrument? Type yes: ').strip().lower() != 'yes': out('Nothing changed.'); return False
    remote.set(data)
    if remote.get() != data: raise IOError('READ BACK DIFFERS. Write %s again, or use MAINTENANCE > DEFAULT (erases stored data)' % backup)
    out('Written, read back and equal.'); return True
def chip(rom, p):
    """the 128 KB of the program chip with new constants. The version text and serial number stay"""
    if len(rom) != 0x20000 or not re.match(rb'\s*5\d\d ', rom[0xFF50:0xFF60]): raise ValueError('not a GR-130 5.xx program of 131072 bytes')
    if problems(p): raise ValueError('refused: ' + '; '.join(problems(p)))
    b = bytearray(rom); b[0xFF70:0xFF90] = struct.pack('<8f', p['e0'], p['e1'], p['e2'], p['nai_constant'], *(p['gm_c%d' % i] for i in range(4))); return bytes(b)
def main(a):
    if len(a) < 3: sys.exit(__doc__)
    c = a[1]
    if c == 'check' and len(a) > 3: sys.exit(0 if check(a[2], a[3:]) else 1)
    elif c == 'show': show(load(a[2]))
    elif c == 'energy' and len(a) > 4:
        old = load(a[2]); pts = []
        for x in a[4:]:
            f, _, n = x.rpartition('=')
            if not f: sys.exit('Write each spectrum as FILE=SOURCE')
            pts += [p for p in measure(f, n.split(',')) if not stabilized(p['h']) and not p['odd']]
        new = fit(pts, old); bad = problems(new)
        if bad: sys.exit('Not saved: ' + '; '.join(bad))
        save(a[3], new); print('\nSaved in %s. Nothing in the instrument has changed.' % a[3])
    elif c == 'dose' and len(a) == 6:
        p = load(a[2]); q = p['dose_factor'] * float(a[5]) / float(a[4]); n = round(q)
        if not 50 <= n <= 200: sys.exit('%.0f %% would be needed. That is no calibration matter, look for a fault.' % q)
        print('Correction %d %%  ->  %d %%' % (p['dose_factor'], n)); save(a[3], dict(p, dose_factor=n))
    elif c == 'chip' and len(a) == 5:
        b = chip(open(a[2], 'rb').read(), load(a[3])); open(a[4], 'xb').write(b); print('Saved. Sum of all bytes: %04X' % (sum(b) & 0xFFFF))
    elif c == 'monitor': monitor(R.Port(a[2]))
    elif c == 'backup' and len(a) > 3: r = R.Remote(R.Port(a[2])); r.connect(); p = F.parameters(r.get()); save(a[3], p); show(p)
    elif c == 'write' and len(a) > 3: write(R.Remote(R.Port(a[2])), load(a[3]), time.strftime('before-%Y%m%d-%H%M%S.json'), ask=None if '--yes' in a else input)
    else: sys.exit(__doc__)
if __name__ == '__main__':
    try: main(sys.argv)
    except KeyboardInterrupt: pass
    except (ValueError, OSError, TimeoutError) as e: sys.exit('Error: %s' % e)
