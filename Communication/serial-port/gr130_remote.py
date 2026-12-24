#!/usr/bin/env python3
"""Talk to a GR-130 in its remote mode (MAINTENANCE > REMOTE). Linux and macOS, no extra packages.
Tested only against the emulator in this repository, never on a real instrument.

  python3 gr130_remote.py PORT version
  python3 gr130_remote.py PORT get params.json        read the 74 bytes of settings
  python3 gr130_remote.py PORT set params.json        write them back: CHANGES THE INSTRUMENT, calibration included
  python3 gr130_remote.py PORT library FILE           send a nuclide library (JSON or SpecView text): REPLACES the one in use
  python3 gr130_remote.py PORT key left|right|down|up|long
  python3 gr130_remote.py PORT capture FILE [quiet s] save what the instrument sends (OUTPUT DATA), until it is quiet

Start the program, then choose REMOTE on the instrument within 25 s (or the other way round)."""
import json, os, sys, time
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import gr130_format as F
KEYS=dict(left=0x30,right=0x31,down=0x32,up=0x33,long=0xB2)
class Port:
    def __init__(s,name):
        import termios,tty
        s.fd=os.open(name,os.O_RDWR|os.O_NOCTTY|os.O_NONBLOCK); tty.setraw(s.fd); a=termios.tcgetattr(s.fd)
        a[2]=termios.CS8|termios.CREAD|termios.CLOCAL; a[4]=a[5]=termios.B9600; termios.tcsetattr(s.fd,termios.TCSANOW,a)
    def write(s,b):
        while b:
            try: b=b[os.write(s.fd,b):]
            except BlockingIOError: time.sleep(.01)
    def read(s,sec):
        """whatever arrives in this time"""
        import select
        o=b''; end=time.monotonic()+sec
        while (left:=end-time.monotonic())>0:
            if select.select([s.fd],[],[],left)[0]:
                b=os.read(s.fd,4096)
                if not b: break
                o+=b
        return o
class Remote:
    def __init__(s,port): s.p=port
    def until(s,ok,sec):
        """collect input until ok(input) is true"""
        o=b''; n=0
        while n<sec:
            o+=s.p.read(.1); n+=.1
            if ok(o): return o
        raise TimeoutError('no complete answer, received: '+o.hex(' '))
    def connect(s,tries=50):
        for _ in range(tries):
            s.p.write(b'U')
            if b'*' in s.p.read(.5): s.p.read(1.5); return
        raise TimeoutError('no answer to U: is the instrument waiting in REMOTE?')
    def ask(s,c,body):
        """send one command letter, return the content between *H and *T"""
        s.p.read(.05); s.p.write(c); h=b'*H\0'+c
        o=s.until(lambda o:h in o and len(o)>=o.index(h)+4+body,3); i=o.index(h)+4; return o[i:i+body]
    def version(s): return int(s.ask(b'V',4))/100
    def get(s): return s.ask(b'P',74)
    def send(s,c,data,good=None):
        s.p.read(.05); s.p.write(c); s.until(lambda o:b'*H\0'+c in o,2); s.p.write(data)
        o=s.until(lambda o:(b'*K' in o and len(o)>=o.index(b'*K')+4) or (b'*!' in o and len(o)>=o.index(b'*!')+4),4+len(data)/900)
        if b'*!' in o: raise IOError('the instrument refused the data')
        k=o[o.index(b'*K')+3]
        if k not in (good or [F.xor(data)]): raise IOError('checksum of the instrument %02X, expected %02X'%(k,F.xor(data)))
    def set(s,b):
        if len(b)!=74: raise ValueError('74 bytes needed')
        s.send(b'D',b)
    def library(s,b):
        F_=F.library(b)
        if F.pack_library(F_)[17:]!=b[17:]: raise ValueError('not a valid library')
        # The instrument can lose count of the last bytes (its receive counter is not protected against its own interrupt),
        # so FF bytes follow the end. Up to 40 of them may stay unread, which changes the checksum only by FF.
        s.send(b'L',b+b'\xff'*40,[F.xor(b),F.xor(b)^255])
    def key(s,name): s.p.write(bytes([KEYS[name]]))
    def capture(s,quiet=5,start=60):
        o=b''; n=0
        while n<(quiet if o else start):
            b=s.p.read(.5); n=0 if b else n+.5; o+=b
        return o
def specview_library(t):
    """a SpecView library: name, then 'need first e1 .. e5 name' lines, END"""
    l=t.replace('\r','\n').split('\n'); r=dict(name=l[0].strip(),nuclides=[])
    for x in l[1:]:
        w=x.replace('END',' ').split()
        if len(w)>=8: r['nuclides'].append(dict(need=int(w[0]),first=int(w[1]),lines=[int(v) for v in w[2:7] if int(v)],name=w[7]))
    return r
def main(a):
    if len(a)<3: sys.exit(__doc__)
    cmd=a[2]; r=Remote(Port(a[1]))
    if cmd=='capture': d=r.capture(float(a[4]) if len(a)>4 else 5); open(a[3],'wb').write(d); print(len(d),'bytes'); return
    if cmd=='library': t=open(a[3]).read(); d=F.pack_library(json.loads(t) if t.lstrip()[:1]=='{' else specview_library(t))
    if cmd=='set': d=F.pack_parameters(json.load(open(a[3])))
    r.connect()
    if cmd=='version': print(r.version())
    elif cmd=='get': json.dump(F.parameters(r.get()),open(a[3],'w'),indent=1); print('saved')
    elif cmd=='set': r.set(d); print('accepted')
    elif cmd=='library': r.library(d); print('accepted')
    elif cmd=='key': r.key(a[3])
    else: sys.exit(__doc__)
if __name__=='__main__': main(sys.argv)
