"""GR-130 CPU board (87020) model: DS80C320, NVRAM with clock, SED1335-type LCD controller,
RS-232 port, link to the measuring processor. The processor core is m80c320.c, built on first use."""
import ctypes as C, os, subprocess
HERE=os.path.dirname(os.path.abspath(__file__))
u8,u16,u32,u64,i=C.c_uint8,C.c_uint16,C.c_uint32,C.c_uint64,C.c_int
class M(C.Structure):
    _fields_=[('rom',u8*0x20000),('nv',u8*0x20000),('ram',u8*256),('sfr',u8*256),('lcd',u8*0x10000),('lregs',u8*64),
     ('cyc',u64),('pc',u32),('bank',i),('latch0',u8),('latch1',u8),('lcdcmd',u8),('lcdn',i),('lcdcur',u16),('lcddir',i),('lcdon',i),
     ('keyint',u8),('keycode',u8),('p34',u8),('p32',u8),('batt_half',u32),
     ('rx0',u8*65536),('rx0h',u32),('rx0t',u32),('tx0',u8*(1<<20)),('tx0n',u32),('rx0next',u64),('tx0done',u64),('tx0busy',i),
     ('rx1',u8*65536),('rx1h',u32),('rx1t',u32),('tx1',u8*(1<<16)),('tx1n',u32),('rx1next',u64),('tx1done',u64),('tx1busy',i),
     ('stop_tx1',i),('inisr',i*3),('idepth',i),('prio',u8*8),('wdnext',u64),('t0acc',u64),
     ('bp',u32*64),('nbp',i),('exe',u32*0x20000),('stopaddr',u32),('err',u32),('trap_x',u32),('trapped',i),('trap_pc',u32),
     ('beeps',u32),('pcring',u16*256),('pcr',u32),('clock_s',u64)]
def lib():
    so=os.path.join(HERE,'m80c320.so'); c=os.path.join(HERE,'m80c320.c')
    if not os.path.exists(so) or os.path.getmtime(so)<os.path.getmtime(c):
        subprocess.check_call(['cc','-O2','-w','-shared','-fPIC','-o',so,c])
    l=C.CDLL(so); l.run.argtypes=[C.POINTER(M),u64]; assert l.size()==C.sizeof(M),(l.size(),C.sizeof(M)); return l
CYC=3_000_000                      # cycles per second at 12 MHz
class Board:
    def __init__(s,rom,nvram=None):
        s.l=lib(); s.m=m=M(); r=open(rom,'rb').read() if isinstance(rom,str) else rom
        C.memmove(m.rom,r,len(r))
        if nvram: C.memmove(m.nv,nvram,len(nvram))
        m.keyint=1; m.keycode=0xC0; m.p34=1; m.p32=1; m.batt_half=0; m.bank=0; m.latch0=4
        for a,v in ((0x81,7),(0x90,0xFF),(0xA0,0),(0xB0,0xFF),(0x8E,1)): m.sfr[a]=v
        m.wdnext=1<<30
        s.slave=None
    # memory
    def x(s,a,n=1,bank=1): o=bank*0x10000+a; return bytes(s.m.nv[o:o+n])
    def xset(s,a,d,bank=1):
        for k,b in enumerate(d): s.m.nv[bank*0x10000+a+k]=b
    def send0(s,d):
        for b in d: s.m.rx0[s.m.rx0t&0xFFFF]=b; s.m.rx0t+=1
    def send1(s,d):
        for b in d: s.m.rx1[s.m.rx1t&0xFFFF]=b; s.m.rx1t+=1
    def tx0(s,start=0): return bytes(s.m.tx0[start:s.m.tx0n])
    def run(s,sec):
        end=s.m.cyc+int(sec*CYC); s.m.stop_tx1=1
        while s.m.cyc<end:
            n=s.m.tx1n; r=s.l.run(C.byref(s.m),end-s.m.cyc)
            if r==2:
                if s.slave: s.slave(s,s.m.tx1[n&0xFFFF])
            elif r==1: return 'bp'
            elif r==3: raise RuntimeError('bad opcode at %05X'%(s.m.err-1))
            elif r==4: return 'trap'
        return None
    def call(s,addr,regs={},sec=5,x={},pushed=None):
        """call one routine: registers by number, returns R0..R7"""
        m=s.m
        for a,v in x.items(): s.xset(a,v)
        for k,v in regs.items():
            if isinstance(k,int): m.ram[k]=v
            else: m.sfr[k=='A' and 0xE0 or 0xF0]=v
        m.sfr[0x81]=0x80; m.ram[0x81]=0xF0; m.ram[0x82]=0xFF; m.sfr[0x81]=0x82; m.sfr[0xD0]=0; m.sfr[0x90]|=0x30; m.sfr[0xA8]=0
        bank=addr&0x10000; m.bank=bank; m.latch0=(m.latch0&~2)|(2 if bank else 0)
        m.pc=addr&0xFFFF; m.bp[0]=bank|0xFFF0; m.nbp=1; r=s.run(sec); m.nbp=0
        assert r=='bp',(r,hex(m.pc)); return list(m.ram[0:8])
    # screen
    def text(s):
        g=s.m.lcd
        return [''.join(chr(g[y*16+x]) if 32<=g[y*16+x]<127 else ('.' if g[y*16+x] else ' ') for x in range(16)) for y in range(16)]
    def bitmap(s,base=0x1000): return [[(s.m.lcd[base+y*16+x//8]>>(7-x%8))&1 for x in range(128)] for y in range(128)]
