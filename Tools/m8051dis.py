#!/usr/bin/env python3
"""Disassembler for 8051-type programs (Keil C51), with 64 KB code banks.

It follows the program from its start addresses instead of reading in a straight
line, so constants are not shown as code. Addresses are file offsets: 1xxxx is
address xxxx in the second 64 KB bank.

  python3 m8051dis.py dump.bin out.asm [--names names.txt] [--entry 1D3A ...]
                      [--inline E3CC=4 --ccase E4CF] [--data 1000-10FF] [--stats]

names.txt has one line per name:   ADDR NAME [; comment]
  C:1234 code     X:1F65 external memory     D:2D internal memory     B:20.3 bit
"""
import argparse, collections, re

SFR = {0x80:'P0',0x81:'SP',0x82:'DPL',0x83:'DPH',0x84:'DPL1',0x85:'DPH1',0x86:'DPS',0x87:'PCON',
 0x88:'TCON',0x89:'TMOD',0x8A:'TL0',0x8B:'TL1',0x8C:'TH0',0x8D:'TH1',0x8E:'CKCON',0x90:'P1',0x91:'EXIF',
 0x98:'SCON0',0x99:'SBUF0',0xA0:'P2',0xA8:'IE',0xA9:'SADDR0',0xAA:'SADDR1',0xB0:'P3',0xB8:'IP',0xB9:'SADEN0',
 0xBA:'SADEN1',0xC0:'SCON1',0xC1:'SBUF1',0xC5:'STATUS',0xC7:'TA',0xC8:'T2CON',0xC9:'T2MOD',0xCA:'RCAP2L',
 0xCB:'RCAP2H',0xCC:'TL2',0xCD:'TH2',0xD0:'PSW',0xD8:'WDCON',0xE0:'ACC',0xE8:'EIE',0xF0:'B',0xF8:'EIP'}
BITS = {0x88:['IT0','IE0','IT1','IE1','TR0','TF0','TR1','TF1'],0x98:['RI_0','TI_0','RB8_0','TB8_0','REN_0','SM2_0','SM1_0','SM0_0'],
 0xA8:['EX0','ET0','EX1','ET1','ES0','ET2','ES1','EA'],0xB8:['PX0','PT0','PX1','PT1','PS0','PT2','PS1'],
 0xC0:['RI_1','TI_1','RB8_1','TB8_1','REN_1','SM2_1','SM1_1','SM0_1'],
 0xC8:['CP_RL2','C_T2','TR2','EXEN2','TCLK','RCLK','EXF2','TF2'],0xD0:['P','F1','OV','RS0','RS1','F0','AC','CY'],
 0xD8:['RWT','EWT','WTRF','WDIF','PFI','EPFI','POR','SMOD_1'],0xE8:['EX2','EX3','EX4','EX5','EWDI'],
 0xF8:['PX2','PX3','PX4','PX5','PWDI']}

def build():
    """opcode -> (mnemonic, operand kinds). a16 a11 rel dir imm imm16 bit nbit dir2(src,dst)"""
    t={}
    src=[('A',[]),('A',[])]
    ops8=[('@R0',[]),('@R1',[])]+[('R%d'%i,[]) for i in range(8)]
    def grp(base,mn,fmt):      # x6..xF
        for i,(o,_) in enumerate(ops8): t[base+6+i]=(mn,fmt.replace('#',o))
    simple={0x00:('NOP',''),0x02:('LJMP','{a16}'),0x03:('RR','A'),0x04:('INC','A'),0x05:('INC','{dir}'),
     0x10:('JBC','{bit}, {rel}'),0x12:('LCALL','{a16}'),0x13:('RRC','A'),0x14:('DEC','A'),0x15:('DEC','{dir}'),
     0x20:('JB','{bit}, {rel}'),0x22:('RET',''),0x23:('RL','A'),0x24:('ADD','A, {imm}'),0x25:('ADD','A, {dir}'),
     0x30:('JNB','{bit}, {rel}'),0x32:('RETI',''),0x33:('RLC','A'),0x34:('ADDC','A, {imm}'),0x35:('ADDC','A, {dir}'),
     0x40:('JC','{rel}'),0x42:('ORL','{dir}, A'),0x43:('ORL','{dir}, {imm}'),0x44:('ORL','A, {imm}'),0x45:('ORL','A, {dir}'),
     0x50:('JNC','{rel}'),0x52:('ANL','{dir}, A'),0x53:('ANL','{dir}, {imm}'),0x54:('ANL','A, {imm}'),0x55:('ANL','A, {dir}'),
     0x60:('JZ','{rel}'),0x62:('XRL','{dir}, A'),0x63:('XRL','{dir}, {imm}'),0x64:('XRL','A, {imm}'),0x65:('XRL','A, {dir}'),
     0x70:('JNZ','{rel}'),0x72:('ORL','C, {bit}'),0x73:('JMP','@A+DPTR'),0x74:('MOV','A, {imm}'),0x75:('MOV','{dir}, {imm}'),
     0x80:('SJMP','{rel}'),0x82:('ANL','C, {bit}'),0x83:('MOVC','A, @A+PC'),0x84:('DIV','AB'),0x85:('MOV','{ddst}, {dsrc}'),
     0x90:('MOV','DPTR, {imm16}'),0x92:('MOV','{bit}, C'),0x93:('MOVC','A, @A+DPTR'),0x94:('SUBB','A, {imm}'),0x95:('SUBB','A, {dir}'),
     0xA0:('ORL','C, {nbit}'),0xA2:('MOV','C, {bit}'),0xA3:('INC','DPTR'),0xA4:('MUL','AB'),0xA5:('DB','0A5h'),
     0xB0:('ANL','C, {nbit}'),0xB2:('CPL','{bit}'),0xB3:('CPL','C'),0xB4:('CJNE','A, {imm}, {rel}'),0xB5:('CJNE','A, {dir}, {rel}'),
     0xC0:('PUSH','{dir}'),0xC2:('CLR','{bit}'),0xC3:('CLR','C'),0xC4:('SWAP','A'),0xC5:('XCH','A, {dir}'),
     0xD0:('POP','{dir}'),0xD2:('SETB','{bit}'),0xD3:('SETB','C'),0xD4:('DA','A'),0xD5:('DJNZ','{dir}, {rel}'),
     0xE0:('MOVX','A, @DPTR'),0xE2:('MOVX','A, @R0'),0xE3:('MOVX','A, @R1'),0xE4:('CLR','A'),0xE5:('MOV','A, {dir}'),
     0xF0:('MOVX','@DPTR, A'),0xF2:('MOVX','@R0, A'),0xF3:('MOVX','@R1, A'),0xF4:('CPL','A'),0xF5:('MOV','{dir}, A')}
    t.update(simple)
    for i in range(8):
        t[0x01+i*32]=('AJMP','{a11}'); t[0x11+i*32]=('ACALL','{a11}')
    for b,m,f in ((0,'INC','#'),(0x10,'DEC','#'),(0x20,'ADD','A, #'),(0x30,'ADDC','A, #'),(0x40,'ORL','A, #'),
                  (0x50,'ANL','A, #'),(0x60,'XRL','A, #'),(0x70,'MOV','#, {imm}'),(0x80,'MOV','{dir}, #'),
                  (0x90,'SUBB','A, #'),(0xA0,'MOV','#, {dir}'),(0xB0,'CJNE','#, {imm}, {rel}'),(0xC0,'XCH','A, #'),
                  (0xD0,'DJNZ','#, {rel}'),(0xE0,'MOV','A, #'),(0xF0,'MOV','#, A')): grp(b,m,f)
    t[0xD6]=('XCHD','A, @R0'); t[0xD7]=('XCHD','A, @R1')
    return t
OPS=build()
SIZE={}
for o,(m,f) in OPS.items():
    n=1
    for k in re.findall(r'\{(\w+)\}',f): n+=2 if k in('a16','imm16') else 1
    SIZE[o]=n

class Insn:
    __slots__=('a','n','m','f','v','op')

def decode(rom,a):
    i=Insn(); i.a=a; i.op=rom[a]; i.m,i.f=OPS[i.op]; i.n=SIZE[i.op]; i.v={}
    bank=a&~0xFFFF; b=rom[a:a+i.n]; p=1
    if len(b)<i.n: return None
    if i.op==0x85: i.v={'dsrc':b[1],'ddst':b[2]}; return i
    for k in re.findall(r'\{(\w+)\}',i.f):
        if k in('a16','imm16'): v=b[p]<<8|b[p+1]; p+=2
        elif k=='a11': v=((a+2)&0xF800)|((i.op>>5)<<8)|b[p]; p+=1
        elif k=='rel': d=b[p]; v=(a+i.n+(d-256 if d>127 else d))&0xFFFF; p+=1
        else: v=b[p]; p+=1
        if k in('a16','a11','rel'): v|=bank
        i.v[k]=v
    return i

def target(i):
    for k in('a16','a11','rel'):
        if k in i.v: return i.v[k]

class Program:
    def __init__(s,rom,inline=None,ccase=(),data=()):
        s.rom=rom; s.code={}; s.owner={}; s.inline=inline or {}; s.ccase=set(ccase)
        s.calls=collections.defaultdict(set); s.jumps=collections.defaultdict(set); s.tables={}; s.funcs=set(); s.blocked=data; s.bad=[]
    def follow(s,start,func=True):
        if func: s.funcs.add(start)
        work=[start]
        while work:
            a=work.pop()
            while True:
                if a in s.code: break
                if a>=len(s.rom) or any(x<=a<=y for x,y in s.blocked): s.bad.append(a); break
                i=decode(s.rom,a)
                if i is None or i.op==0xA5: s.bad.append(a); break
                clash=[x for x in range(a,a+i.n) if x in s.owner]
                if clash: s.bad.append(a); break
                s.code[a]=i
                for x in range(a,a+i.n): s.owner[x]=a
                nx=a+i.n; t=target(i)
                if i.m in('LCALL','ACALL'):
                    s.calls[t].add(a)
                    if t in s.ccase:
                        s.tables[nx]=e=[]; p=nx
                        while s.rom[p]|s.rom[p+1]:
                            d=(a&~0xFFFF)|s.rom[p]<<8|s.rom[p+1]; e.append((s.rom[p+2],d)); p+=3
                        d=(a&~0xFFFF)|s.rom[p+2]<<8|s.rom[p+3]; e.append((None,d))
                        for x in range(nx,p+4): s.owner[x]=nx
                        for _,d in e: s.jumps[d].add(a); work.append(d)
                        if t not in s.funcs: s.follow(t)
                        break
                    if t not in s.funcs: s.follow(t)
                    if t in s.inline:
                        k=s.inline[t]; s.tables[nx]=('bytes',k)
                        for x in range(nx,nx+k): s.owner[x]=nx
                        nx+=k
                    a=nx; continue
                if i.m in('LJMP','AJMP','SJMP'):
                    s.jumps[t].add(a); a=t; continue
                if i.m in('RET','RETI'): break
                if i.op==0x73: s.jmptable(a,work); break
                if t is not None: s.jumps[t].add(a); work.append(t)
                a=nx
    def jmptable(s,a,work):
        """MOV DPTR,#table ... JMP @A+DPTR with a table of AJMP or LJMP"""
        for back in range(1,14):
            i=s.code.get(a-back)
            if i and i.op==0x90:
                t=(a&~0xFFFF)|i.v['imm16']; p=t
                while p<len(s.rom) and (s.rom[p]&0x1F==1 or s.rom[p]==2):
                    j=decode(s.rom,p); s.jumps[p].add(a); work.append(p); p+=j.n
                return
        s.bad.append(a)

def load_names(path):
    n={'C':{},'X':{},'D':{},'B':{}}; com={}
    if path:
        for l in open(path):
            l=l.rstrip('\n')
            m=re.match(r'([CXDB]):([0-9A-Fa-f]+(?:\.\d)?)\s+(\S+)\s*(?:;\s*(.*))?$',l)
            if not m: continue
            k,a,nm,c=m.groups()
            if k=='B': b,_,x=a.partition('.'); a=(int(b,16)-0x20)*8+int(x) if int(b,16)<0x80 else int(b,16)+int(x)
            else: a=int(a,16)
            n[k][a]=nm
            if c: com[(k,a)]=c
    return n,com

class Printer:
    def __init__(s,p,names,com): s.p=p; s.n=names; s.com=com
    def dir(s,v): return s.n['D'].get(v) or (SFR.get(v) if v>=0x80 else None) or '%02Xh'%v
    def bit(s,v):
        if v in s.n['B']: return s.n['B'][v]
        if v<0x80: return '%02X.%d'%(0x20+v//8,v&7)
        b=v&0xF8
        if b in BITS and (v&7)<len(BITS[b]): return BITS[b][v&7]
        return '%s.%d'%(SFR.get(b,'%02Xh'%b),v&7)
    def lab(s,a): 
        if a in s.n['C']: return s.n['C'][a]
        return ('sub_%04X' if a in s.p.funcs else 'L%04X')%a
    def text(s,i):
        o={}
        for k,v in i.v.items():
            if k in('a16','a11','rel'): o[k]=s.lab(v)
            elif k in('dir','ddst','dsrc'): o[k]=s.dir(v)
            elif k=='bit': o[k]=s.bit(v)
            elif k=='nbit': o[k]='/'+s.bit(v)
            elif k=='imm': o[k]='#%02Xh'%v
            elif k=='imm16': o[k]='#'+(s.n['X'].get(v) or '%04Xh'%v)
        return '%-6s %s'%(i.m,i.f.format(**o))
    def string(s,b,a):
        v=(a&~0xFFFF)|b; e=v
        while e<len(s.p.rom) and (32<=s.p.rom[e]<127) and e-v<60: e+=1
        return s.p.rom[v:e].decode() if e-v>=3 and v not in s.p.owner else None
    def write(s,f):
        p=s.p; rom=p.rom; a=0
        used=[x for x in range(len(rom)) if rom[x]!=0xFF]; last=used[-1]+1
        while a<last:
            if a in p.code:
                i=p.code[a]
                if a in p.funcs or a in p.jumps or a in s.n['C']:
                    c=p.calls.get(a,())
                    if a in p.funcs:
                        f.write('\n; ---- %s ----'%s.lab(a))
                        if ('C',a) in s.com: f.write('  '+s.com[('C',a)])
                        f.write('\n')
                        if c: 
                            l=sorted(c); f.write('; called from %s%s\n'%(' '.join('%04X'%x for x in l[:12]),' and %d more'%(len(l)-12) if len(l)>12 else ''))
                    f.write('%s:\n'%s.lab(a))
                t=s.text(i); note=''
                if i.op==0x90 and i.v['imm16'] not in s.n['X']: 
                    st=s.string(i.v['imm16'],a)
                    if st and i.v['imm16']>0x100: note='  ; maybe "%s"'%st
                if ('X',i.v.get('imm16')) in s.com: note='  ; '+s.com[('X',i.v['imm16'])]
                f.write('%05X  %-9s %s%s\n'%(a,rom[a:a+i.n].hex(),t,note)); a+=i.n
            elif a in p.tables:
                t=p.tables[a]
                if isinstance(t,tuple):
                    f.write('%05X  %-9s DB     constant\n'%(a,rom[a:a+t[1]].hex())); a+=t[1]
                else:
                    q=a
                    for v,d in t:
                        k=3 if v is not None else 4
                        f.write('%05X  %-9s %s -> %s\n'%(q,rom[q:q+k].hex(),'case %02X'%v if v is not None else 'default',s.lab(d))); q+=k
                    a=q
            else:
                e=a
                while e<last and e not in p.owner and (e==a or e not in s.n['C']): e+=1
                if all(x==0xFF for x in rom[a:e]): f.write('\n%05X  empty (FF) to %05X\n'%(a,e-1)); a=e; continue
                if a in s.n['C']: f.write('\n%s:   %s\n'%(s.n['C'][a],s.com.get(('C',a),'')))
                else: f.write('\n; data %05X-%05X\n'%(a,e-1))
                while a<e:
                    b=rom[a:min(e,a+16)]
                    if len(b)==16 and set(b)=={0xFF}:
                        q=a
                        while q+16<=e and set(rom[q:q+16])=={0xFF}: q+=16
                        f.write('%05X  FF to %05X\n'%(a,q-1)); a=q; continue
                    f.write('%05X  %-47s |%s|\n'%(a,b.hex(' '),''.join(chr(x) if 32<=x<127 else '.' for x in b))); a+=16
                a=e

def main():
    ap=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('rom'); ap.add_argument('out'); ap.add_argument('--names'); ap.add_argument('--entry',nargs='*',default=[])
    ap.add_argument('--inline',nargs='*',default=[]); ap.add_argument('--ccase',nargs='*',default=[]); ap.add_argument('--data',nargs='*',default=[])
    ap.add_argument('--stats',action='store_true')
    o=ap.parse_args(); rom=open(o.rom,'rb').read()
    p=Program(rom,{int(x.split('=')[0],16):int(x.split('=')[1]) for x in o.inline},[int(x,16) for x in o.ccase],
              [tuple(int(y,16) for y in x.split('-')) for x in o.data])
    n,com=load_names(o.names)
    for e in o.entry: p.follow(int(e,16))
    for a in sorted(n['C']):
        if n['C'][a][:4] not in('str_','tab_','dat_') and a not in p.code: p.follow(a)
    with open(o.out,'w') as f: Printer(p,n,com).write(f)
    if o.stats:
        print('%d instructions, %d routines, %d code bytes, %d inline'%(len(p.code),len(p.funcs),sum(i.n for i in p.code.values()),len(p.owner)-sum(i.n for i in p.code.values())))
        print('stopped at:',[hex(x) for x in p.bad])
        g=None; 
        for a in range(len(rom)+1):
            free=a<len(rom) and a not in p.owner and rom[a]!=0xFF
            if free and g is None: g=a
            if not free and g is not None:
                if a-g>2: print('gap %05X-%05X %5d  %s'%(g,a-1,a-g,rom[g:g+24].hex()))
                g=None
if __name__=='__main__': main()
