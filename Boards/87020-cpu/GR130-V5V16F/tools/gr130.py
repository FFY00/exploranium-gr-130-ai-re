"""A whole GR-130 in software: the CPU board running the real program, with a model of the measuring
processor, buttons, battery, clock, detector and radiation source.

The measuring processor's own program has not been read. The model answers its commands in the way the
CPU board's program expects (see 5-serial-protocol.md); numbers it sends are invented, not measured."""
import datetime, math, os, random, struct
from board import Board, CYC
HERE=os.path.dirname(os.path.abspath(__file__))
FW=os.path.join(HERE,'../../../../Firmware/GR130-87020-U3-5V16F-1475.bin')
LEFT,RIGHT,DOWN,UP=0,1,2,3
LINES={'Cs-137':[(662,1.0),(32,.35)],'Co-60':[(1173,1.0),(1332,.9)],'K-40':[(1461,1.0)],'Am-241':[(60,1.0)],
       'Ba-133':[(356,1.0),(81,.6),(303,.35)],'Tc-99m':[(140,1.0)],'none':[]}
def poisson(r,m): return max(0,int(round(r.gauss(m,math.sqrt(m))))) if m>30 else sum(1 for _ in iter(lambda q=[1.0]:(q.__setitem__(0,q[0]*r.random()),q[0])[1]>math.exp(-m),False)) if m>0 else 0
class GR130(Board):
    def __init__(s,rom=FW,nvram=None,when=datetime.datetime(2024,3,14,9,26,0),answers=True,volts=0x34):
        super().__init__(rom,nvram); s.t0=when; s.answers=answers; s.m.p34=0; s.log=[]
        s.slave=GR130.command; s.range3=0; s.rng=random.Random(130)
        s.sources={}; s.background=60.0; s.gain0=128.0; s.gm=0; s.dead=0.0; s.live=1; s.last=0; s.res=.075
        s.set_battery(volts)
    # ---- outside world
    def set_battery(s,v):
        """v = value the program should read: volts x 20 (3Ch = 3.0 V, 28h = 2.0 V, 20h = 1.6 V)"""
        t=bytes(s.m.rom[:0x10000]); a=t.index(bytes([61,60,60,59,59,58,58,57]))-0x41   # the program's own table
        n=min((k for k in range(0x41,0x87) if t[a+k]<=v),default=0x86); s.m.batt_half=n*6//4
    def clock(s):
        n=s.t0+datetime.timedelta(seconds=s.m.cyc/CYC); b=lambda v:(v//10)<<4|v%10
        if not s.x(0xFFF8)[0]&0xC0: s.xset(0xFFF9,[b(n.second),b(n.minute),b(n.hour),n.isoweekday(),b(n.day),b(n.month),b(n.year%100)])
    def go(s,sec):
        e=s.m.cyc+int(sec*CYC)
        while s.m.cyc<e: s.clock(); s.run(min(.25,(e-s.m.cyc)/CYC))
    def key(s,code,hold=.15,after=.35):
        s.m.keycode=code<<6; s.m.keyint=0; s.go(hold); s.m.keyint=1; s.m.keycode=0xC0; s.go(after)
    def selected(s):
        """text of the highlighted line"""
        g=s.bitmap(); n=[sum(all(g[y][x] for y in range(8*r,8*r+8)) for x in range(128)) for r in range(16)]; r=max(range(3,16),key=lambda k:n[k])
        return s.text()[r].strip() if n[r]>=32 else ''
    def choose(s,name,after=1.0):
        """move to a menu line and enter it with a long press DOWN"""
        for _ in range(16):
            if s.selected().startswith(name): s.key(DOWN,hold=2.,after=after); return
            s.key(DOWN)
        raise RuntimeError('no line %s; at %r'%(name,s.selected()))
    def long(s,after=1.0): s.key(DOWN,hold=2.,after=after)
    def screen(s): return [l.rstrip() for l in s.text()]
    # ---- detector
    def channel(s,e):
        e0,e1,e2=struct.unpack('<3f',bytes(s.m.rom[0xFF70:0xFF7C])); lo,hi=0.,600.
        for _ in range(40):
            c=(lo+hi)/2; lo,hi=(c,hi) if e0+e1*c+e2*c*c<e else (lo,c)
        return lo*(1 if s.range3 else 2)*(122+s.x(0x2113)[0])/(122+s.gain0)
    def rate(s):
        r=[s.background*math.exp(-c/45)/45 for c in range(256)]
        for n,a in s.sources.items():
            for e,w in LINES[n]:
                c0=s.channel(e); sg=s.res*c0*math.sqrt(662/e)/2.355
                for c in range(256):
                    r[c]+=a*w*math.exp(-.5*((c-c0)/sg)**2)/(sg*2.507)
                    if e>400 and c<c0*.72: r[c]+=a*w*1.2/(c0*.72)
        return [0]*6+r[6:]
    # ---- measuring processor
    def command(s,c):
        s.log.append((s.m.cyc/CYC,chr(c)))
        if not s.answers: return
        s.m.rx1next=s.m.cyc+400                        # 0.13 ms before the first answer byte
        def reply(d):
            x=0x2A
            for b in d: x^=b
            s.send1(bytes(d)+bytes([x]))
        c=chr(c); r=s.rate() if c in 'YM' else None
        # P3.4: the program waits for low after a reset and for high after 'S'
        s.m.p34=1 if c=='S' else 0
        if c in 'ULCS': reply(b'')
        elif c=='T': reply(b'\0')
        elif c=='G': reply(b'\0') if s.range3 else s.send1(b'\0\0')
        elif c=='Y':
            ms=50; n=poisson(s.rng,sum(r)*ms/1000); s.gm+=poisson(s.rng,sum(r)*ms/50000)
            reply(struct.pack('>BHHI',0,n,ms,s.gm))
        elif c=='M':
            s.gm+=poisson(s.rng,sum(r)/50); live=int(1000*(1-s.dead)) if s.live else int(1000/(1-s.dead))
            reply(struct.pack('>BHHI',0,0,live,s.gm)+b''.join(struct.pack('>H',poisson(s.rng,x)) for x in r))
    def show(s): print('t=%.1f'%(s.m.cyc/CYC)); print('\n'.join('|'+l for l in s.text()))
    def png(s,path,k=3):
        """draw the screen the way the controller does: text and picture layers combined (XOR)"""
        from PIL import Image
        g=s.bitmap(); f=font(); im=Image.new('L',(128,128),0); p=im.load()
        for y in range(16):
            for x in range(16):
                ch=s.m.lcd[y*16+x]
                for r,b in enumerate(f.get(ch,[0]*8)):
                    for q in range(8):
                        if b>>(7-q)&1: p[x*8+q,y*8+r]=1
        out=Image.new('RGB',(128,128)); o=out.load()
        for y in range(128):
            for x in range(128): o[x,y]=(30,40,36) if (p[x,y]^g[y][x]) else (176,190,160)
        out=out.resize((128*k,128*k),0); b=Image.new('RGB',(128*k+4*k,128*k+4*k),(176,190,160)); b.paste(out,(2*k,2*k)); b.save(path)
FONT="""0000000000 00005F0000 0007000700 147F147F14 242A7F2A12 2313086462 3649562050 0005030000 001C224100 0041221C00 14083E0814 08083E0808 0050300000 0808080808 0060600000 2010080402
3E5149453E 00427F4000 4261514946 2141454B31 1814127F10 2745454539 3C4A494930 0171090503 3649494936 064949291E 0036360000 0056360000 0814224100 1414141414 0041221408 0201510906
324979413E 7E1111117E 7F49494936 3E41414122 7F4141221C 7F49494941 7F09090901 3E4149497A 7F0808087F 00417F4100 2040413F01 7F08142241 7F40404040 7F020C027F 7F0408107F 3E4141413E
7F09090906 3E4151215E 7F09192946 4649494931 01017F0101 3F4040403F 1F2040201F 3F4038403F 6314081463 0708700807 6151494543 007F414100 0204081020 0041417F00 0402010204 4040404040
0001020400 2054545478 7F48444438 3844444420 384444487F 3854545418 087E090102 0C5252523E 7F08040478 00447D4000 2040443D00 7F10284400 00417F4000 7C04180478 7C08040478 3844444438
7C14141408 081414187C 7C08040408 4854545420 043F444020 3C4040207C 1C2040201C 3C4030403C 4428102844 0C5050503C 4464544C44"""
_f=None
def font():
    """5x7 characters. The controller's own character generator is not dumped, so shapes may differ a little."""
    global _f
    if _f is None:
        _f={}
        for k,h in enumerate(FONT.split()):
            c=bytes.fromhex(h); _f[32+k]=[sum(((c[x]>>y)&1)<<(6-x) for x in range(5)) for y in range(8)]
    return _f
