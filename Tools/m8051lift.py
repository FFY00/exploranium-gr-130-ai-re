#!/usr/bin/env python3
"""C-like listing of 8051 programs made with Keil C51, on top of m8051dis.py.

Registers are followed inside each piece of straight code, byte pairs are joined to 16 and 32 bit
values, and the Keil runtime routines (long, float, pointer, switch) become operators. It is a reading
aid, not compilable source: jumps that do not fit a loop or an if stay as goto, and a write through a
computed address is assumed not to change a variable with a fixed address.

  python3 m8051lift.py dump.bin out.pseudo.c --names names.txt --rt runtime.txt [options of m8051dis.py]

runtime.txt: ADDR KIND   (kinds: see RT below)
Notation: x[..] external memory, c[..] program memory, d[..] internal memory, _w 16 bit, _l 32 bit or float.
"""
import argparse,sys,os,re,struct,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import m8051dis as D
from m8051dis import Program,decode,target,load_names,Printer
REGS=['A','B','C','DPL','DPH','DPL1','DPH1']+['R%d'%i for i in range(8)]
LONG=('R4','R5','R6','R7')
K=lambda v,n=1:('k',v&((1<<8*n)-1),n)
def size(e):
    t=e[0]
    if t in('k',): return e[2]
    if t=='m': return e[3]
    if t in('op','call','fn'): return e[-1]
    if t=='t': return e[2]
    if t=='zx': return e[2]
    if t=='cat': return sum(size(x) for x in e[1])
    return 1
def isk(e): return e[0]=='k'
def add(a,b,n):
    if isk(a) and isk(b): return K(a[1]+b[1],n)
    if isk(a): a,b=b,a
    if isk(b):
        if b[1]==0: return a if size(a)==n else ('zx',a,n)
        if a[0]=='op' and a[1]=='+' and isk(a[3]) and a[4]==n: return add(a[2],K(a[3][1]+b[1],n),n)
    if a==b: return op('*',a,K(2,n),n)
    if a[0]=='op' and a[1]=='*' and isk(a[3]) and a[2]==b: return op('*',b,K(a[3][1]+1,n),n)
    if a==b and 0: pass
    if a[0]=='op' and a[1]=='*' and a==b: return op('*',a[2],K(a[3][1]*2,n),n)
    return ('op','+',a,b,n)
def sub(a,b,n):
    if isk(a) and isk(b): return K(a[1]-b[1],n)
    if isk(b) and b[1]==0: return a
    return ('op','-',a,b,n)
def op(o,a,b,n):
    if o=='+': return add(a,b,n)
    if isk(a) and isk(b):
        x,y=a[1],b[1]
        r={'&':x&y,'|':x|y,'^':x^y,'*':x*y,'<<':x<<y if y<64 else 0,'>>':x>>y}.get(o)
        if r is not None: return K(r,n)
    if o in'&|^*' and isk(a): a,b=b,a
    if o=='|' and isk(b) and b[1]==0: return a
    if o=='^' and isk(b) and b[1]==0: return a
    if o=='^' and isk(b) and a[0]=='op' and a[1]=='^' and isk(a[3]): return op('^',a[2],K(a[3][1]^b[1],n),n)
    if o=='&' and isk(b) and b[1]==(1<<8*n)-1: return a
    if o=='&' and isk(b) and b[1]==0: return K(0,n)
    if o=='*' and isk(b) and a[0]=='op' and a[1]=='*' and isk(a[3]): return op('*',a[2],K(a[3][1]*b[1],n),n)
    if o=='*' and isk(b) and b[1]==1: return a if size(a)==n else ('zx',a,n)
    return ('op',o,a,b,n)
def byte(e,k):
    n=size(e)
    if k>=n: return K(0)
    if e[0]=='k': return K(e[1]>>8*k)
    if n==1: return e
    if e[0]=='zx': return byte(e[1],k)
    if e[0]=='cat':
        for x in reversed(e[1]):
            if k<size(x): return byte(x,k)
            k-=size(x)
    if e[0]=='m' and type(e[2]) is int: return ('m',e[1],e[2]+n-1-k,1)
    if e[0]=='m': return ('m',e[1],add(e[2],K(n-1-k,2),2),1)
    if e[0]=='op' and e[1] in'+-':
        s=trunc(e,k+1)
        if k==0: return s if s[0]!='byte' else s
        return ('byte',s,k)
    if e[0]=='op' and e[1]=='*' and k==0 : return op('*',byte(e[2],0),byte(e[3],0),1)
    return ('byte',e,k)
def trunc(e,n):
    if size(e)<=n: return e
    if e[0]=='k': return K(e[1],n)
    if e[0]=='zx' : return trunc(e[1],n) if size(e[1])>=n else ('zx',e[1],n)
    if e[0]=='op' and e[1]=='+': return add(trunc(e[2],n),trunc(e[3],n),n)
    if e[0]=='op' and e[1]=='-': return sub(trunc(e[2],n),trunc(e[3],n),n)
    return comb([byte(e,k) for k in range(n-1,-1,-1)])
def comb(b):
    """join bytes, most significant first"""
    b=list(b); n=len(b)
    if n==1: return b[0]
    if all(isk(x) for x in b):
        v=0
        for x in b: v=v<<8|x[1]
        return K(v,n)
    h=b[0]
    if h[0]=='byte' and size(h[1])==n and h[2]==n-1 and all(byte(h[1],n-1-i)==b[i] for i in range(n)): return h[1]
    if all(x[0]=='m' and x[3]==1 and x[1]==h[1] for x in b):
        if type(h[2]) is int:
            if all(b[i][2]==h[2]+i for i in range(n)): return ('m',h[1],h[2],n)
        elif all(type(b[i][2]) is not int and b[i][2]==add(h[2],K(i,2),2) for i in range(n)): return ('m',h[1],h[2],n)
    if isk(h) and h[1]==0:
        r=comb(b[1:]); 
        if r[0]=='zx': return ('zx',r[1],n)
        return ('zx',r,n)
    if n==2 and isk(h) and not isk(b[1]): return ('op','+',('zx',b[1],2),K(h[1]<<8,2),2)
    if n>2:
        q=comb(b[1:])
        if q[0]!='cat': return ('cat',(h,q))
    return ('cat',tuple(b))
def lt(a,b,n): return ('lt',a,b,'')
def reads(e,f):
    """does e contain a memory read for which f is true"""
    if type(e) is not tuple: return False
    if e and e[0]=='m' and f(e): return True
    if e and e[0]=='bit' and f(e): return True
    return any(reads(x,f) for x in e if type(x) is tuple)
def uses(e,s):
    if type(e) is not tuple: return
    if e and e[0]=='r': s.add(e[1]); return
    for x in e:
        if type(x) is tuple: uses(x,s)

class Lift:
    def __init__(s,p,names,com,rt):
        s.p=p; s.n=names; s.com=com; s.rt=rt; s.pr=Printer(p,names,com); s.rom=p.rom
        s.fn={}; s.sum={}
        for f in p.funcs: s.fn[f]=s.blocks(f)
        s.summaries()
    # ---- control flow
    def blocks(s,f):
        p=s.p; seen=set(); work=[f]; start={f}; ins=[]
        while work:
            a=work.pop()
            while a in p.code and a not in seen:
                i=p.code[a]; seen.add(a); nx=a+i.n
                if i.m in('LCALL','ACALL'):
                    t=target(i); tb=p.tables.get(nx)
                    if t in p.ccase:
                        for _,d in tb: start.add(d); work.append(d)
                        break
                    if t in p.inline: nx+=p.inline[t]
                    a=nx; continue
                if i.m in('LJMP','AJMP','SJMP'):
                    t=target(i)
                    if t in p.funcs and t!=f: break
                    start.add(t); a=t; continue
                if i.m in('RET','RETI') or i.op==0x73: 
                    if i.op==0x73:
                        for t,src in p.jumps.items():
                            if a in src: start.add(t); work.append(t)
                    break
                t=target(i)
                if t is not None:
                    start.add(nx)
                    if not(t in p.funcs and t!=f): start.add(t); work.append(t)
                a=nx
        B={}; cur=None
        for a in sorted(seen):
            if cur is None or a in start or a!=end: cur=B[a]=[]
            i=p.code[a]; cur.append(i); end=a+i.n
            if i.m in('LCALL','ACALL') and target(i) in p.inline: end+=p.inline[target(i)]
        s_={}
        for b,l in B.items():
            i=l[-1]; t=target(i); nx=i.a+i.n
            if i.m in('LCALL','ACALL') and t in p.inline: nx+=p.inline[t]
            if i.m in('RET','RETI'): s_[b]=[]
            elif i.op==0x73: s_[b]=[x for x,src in p.jumps.items() if i.a in src]
            elif i.m in('LCALL','ACALL') and t in p.ccase: s_[b]=list(dict.fromkeys(d for _,d in p.tables[i.a+i.n]))
            elif i.m in('LJMP','AJMP','SJMP'): s_[b]=[t] if t in B else []
            elif t is not None and i.m not in('LCALL','ACALL'): s_[b]=([nx] if nx in B else [])+([t] if t in B else [])
            else: s_[b]=[nx] if nx in B else []
        return B,s_
    # ---- register use
    RTU={'lpush':(LONG,()),'lpop':((),LONG),'lquot':((),LONG),'ldx':(('DPL','DPH'),LONG+('DPL','DPH','A')),'ldc':(('DPL','DPH'),LONG+('DPL','DPH','A')),
      'stx':(LONG+('DPL','DPH'),('DPL','DPH','A')),'stk':(('DPL','DPH'),('DPL','DPH','A','R0','B')),'ldg':(('R1','R2','R3'),LONG+('DPL','DPH','A','R0')),
      'stg':(LONG+('R1','R2','R3'),('DPL','DPH','A','R0')),'ldgo':(('R1','R2','R3','DPL','DPH'),LONG+('DPL','DPH','A','R0')),'stgo':(LONG+('R1','R2','R3','DPL','DPH'),('DPL','DPH','A','R0')),
      'stkg':(('R1','R2','R3','DPL','DPH'),('DPL','DPH','A','R0')),
      'gb':(('R1','R2','R3'),('A','DPL','DPH')),'gbo':(('R1','R2','R3','DPL','DPH'),('A','DPL','DPH')),'sgb':(('A','R1','R2','R3'),('DPL','DPH')),'sgbo':(('A','R1','R2','R3','DPL','DPH'),('DPL','DPH','B')),
      'gw':(('R1','R2','R3'),('A','B','DPL','DPH')),'gwo':(('R1','R2','R3','DPL','DPH'),('A','B','DPL','DPH')),'sgw':(('A','B','R1','R2','R3'),('DPL','DPH')),'sgwo':(('A','B','R1','R2','R3','DPL','DPH'),('DPL','DPH')),
      'off':(('A','B','DPL','DPH'),('A','B','DPL','DPH','C')),'ldp':(('DPL','DPH'),('R1','R2','R3','A','DPL','DPH')),'stp':(('R1','R2','R3','DPL','DPH'),('A','DPL','DPH')),
      'imul':(('R4','R5','R6','R7'),('R6','R7','A','B','R0','C')),'idiv':(('R4','R5','R6','R7'),('R4','R5','R6','R7','A','B','R0','C')),'sdiv':(('R4','R5','R6','R7'),('R4','R5','R6','R7','A','B','R0','C')),
      'fcmp':(LONG,('A','C')+LONG),'cmp':(LONG,('A','C')),'neg':(LONG,LONG+('A','C')),'xinc':(('DPL','DPH','A'),('A','B','DPL','DPH','R0','C')),'xadd':(('DPL','DPH','A','B'),('A','B','DPL','DPH','R0','C')),
      'bin':(LONG,LONG+('A','B','C','R0','R1','R2','R3')),'ldiv':(LONG,LONG+('A','B','C','R0','R1','R2','R3')),'tof':(LONG,LONG+('A','B','C','R1')),'tofi':(('R4','R5','A'),LONG+('A','B','C','R1')),'tofc':(('R4','A'),LONG+('A','B','C','R1')),'toi':(LONG,LONG+('A','B','C','R2')),
      'sw':(('A',),('A','R0','DPL','DPH')),'shr':(LONG+('R0',),LONG+('A','C','R0')),'un':(LONG,LONG+('A','B','C','R0','R1','R2','R3'))}
    def usedef(s,i):
        o=i.op; k=o&15; h=o>>4; u=[]; d=[]; m=i.m; f=i.f
        def dirr(v): return 'R%d'%v if v<8 else {0xE0:'A',0xF0:'B',0x82:'DPL',0x83:'DPH',0x84:'DPL1',0x85:'DPH1'}.get(v)
        def rd(t):
            if t=='A': u.append('A')
            elif re.fullmatch('R\\d',t): u.append(t)
            elif t in('@R0','@R1'): u.append(t[1:])
            elif t in('{dir}','{dsrc}'): u.append(dirr(i.v[t[1:-1]]))
        def wr(t):
            if t=='A': d.append('A')
            elif re.fullmatch('R\\d',t): d.append(t)
            elif t in('@R0','@R1'): u.append(t[1:])
            elif t in('{dir}','{ddst}'): d.append(dirr(i.v[t[1:-1]]))
        a=[x.strip() for x in f.split(',')] if f else []
        if m in('LCALL','ACALL') or (m in('LJMP','AJMP','SJMP') and target(i) in s.p.funcs):
            t=target(i); 
            if t in s.rt: U,Df=s.RTU[s.rt[t].split(':')[0]]; return list(U),list(Df)
            if t in s.sum: return list(s.sum[t][0]),list(s.sum[t][1])
            return [],[]
        if m=='MOV':
            if o==0x90: d+=['DPL','DPH']
            elif a[0]=='C': d.append('C')
            elif a[1]=='C': u.append('C')
            else: rd(a[1]); wr(a[0])
        elif m in('ADD','ORL','ANL','XRL'):
            if a[0]=='C': u.append('C'); d.append('C')
            else:
                rd(a[0]); rd(a[1]); wr(a[0])
                if m=='ADD': d.append('C')
                if m=='XRL' and a[1]=='A' and 0: pass
        elif m in('ADDC','SUBB'): rd(a[1]); u+=['A','C']; d+=['A','C']
        elif m in('INC','DEC'):
            if a[0]=='DPTR': u+=['DPL','DPH']; d+=['DPL','DPH']
            else: rd(a[0]); wr(a[0])
        elif m in('CLR','SETB','CPL'):
            if a[0]=='C': d.append('C'); (m=='CPL') and u.append('C')
            elif a[0]=='A': d.append('A'); (m=='CPL') and u.append('A')
        elif m in('RR','RL','SWAP'): u.append('A'); d.append('A')
        elif m in('RRC','RLC'): u+=['A','C']; d+=['A','C']
        elif m in('MUL','DIV'): u+=['A','B']; d+=['A','B','C']
        elif m=='XCH': rd(a[1]); u.append('A'); wr(a[1]); d.append('A')
        elif m=='DA': u+=['A','C']; d+=['A','C']
        elif m=='MOVX':
            for x in a:
                if x=='@DPTR': u+=['DPL','DPH']
                elif x[0]=='@': u.append(x[1:])
            if a[0]=='A': d.append('A')
            else: u.append('A')
        elif m=='MOVC': u+=['A']+(['DPL','DPH'] if 'DPTR' in f else []); d.append('A')
        elif m=='JMP': u+=['A','DPL','DPH']
        elif m in('JZ','JNZ'): u.append('A')
        elif m in('JC','JNC'): u.append('C')
        elif m=='CJNE': rd(a[0]); rd(a[1]); d.append('C')
        elif m=='DJNZ': rd(a[0]); wr(a[0])
        elif m=='PUSH': rd(a[0])
        elif m=='POP': wr(a[0])
        elif m in('JB','JNB') and i.v['bit']>=0xE0 and i.v['bit']<0xE8: u.append('A')
        if 'bit' in i.v:
            q=i.v['bit']&0xF8
            r={0xE0:'A',0xF0:'B'}.get(q)
            if r: u.append(r); (m in('MOV','SETB','CLR','CPL')) and d.append(r)
            if i.v['bit']==0xD7: (d if m in('SETB','CLR') else u).append('C')
        return [x for x in u if x],[x for x in d if x]
    def summaries(s):
        for f in s.fn: s.sum[f]=(frozenset(),frozenset())
        s.ud={}
        for it in range(12):
            ch=False
            for f,(B,S) in s.fn.items():
                if f in s.rt: continue
                w=set(); g={}
                for b,l in B.items():
                    U=set();Df=set()
                    for i in l:
                        u,d=s.usedef(i); U|=set(u)-Df; Df|=set(d); 
                    g[b]=(U,Df); w|=Df
                L={b:set() for b in B}; go=True
                while go:
                    go=False
                    for b in sorted(B,reverse=True):
                        o=set().union(*[L[x] for x in S[b]]) if S[b] else set()
                        n=g[b][0]|(o-g[b][1])
                        if n!=L[b]: L[b]=n; go=True
                n=(frozenset(L[f]),frozenset(w))
                if n!=s.sum[f]: s.sum[f]=n; ch=True
            if not ch: break
    def live(s,f):
        B,S=s.fn[f]; ret=s.retregs.get(f,set())
        L={b:set() for b in B}; go=True; g={}
        for b,l in B.items():
            U=set();Df=set()
            for i in l: u,d=s.usedef(i); U|=set(u)-Df; Df|=set(d)
            if l[-1].m=='RET': U|=ret-Df
            g[b]=(U,Df)
        while go:
            go=False
            for b in sorted(B,reverse=True):
                o=set().union(*[L[x] for x in S[b]]) if S[b] else set()
                n=g[b][0]|(o-g[b][1])
                if n!=L[b]: L[b]=n; go=True
        out={}
        for b,l in B.items():
            cur=set().union(*[L[x] for x in S[b]]) if S[b] else set()
            if l[-1].m=='RET': cur|=ret
            for i in reversed(l):
                out[i.a]=set(cur); u,d=s.usedef(i); cur=(cur-set(d))|set(u)
        return L,out
    def returns(s):
        s.retregs=collections.defaultdict(set)
        for it in range(4):
            new=collections.defaultdict(set)
            for f in s.fn:
                if f in s.rt: continue
                L,out=s.live(f); B,S=s.fn[f]
                for l in B.values():
                    for i in l:
                        if i.m in('LCALL','ACALL'):
                            t=target(i)
                            if t in s.sum and t not in s.rt: new[t]|=out[i.a]&s.sum[t][1]&{'R1','R2','R3','R4','R5','R6','R7'}
                        elif i.m in('LJMP','AJMP','SJMP') and target(i) in s.p.funcs and target(i)!=f and target(i) not in s.rt: new[target(i)]|=s.retregs[f]&s.sum[target(i)][1]
            if new==s.retregs: break
            s.retregs=new
    # ---- text
    def cstr(s,a,bank):
        a=(a&0xFFFF)|bank; e=a
        while e<len(s.rom) and e-a<90 and (32<=s.rom[e]<127 or s.rom[e] in(10,13)): e+=1
        if e-a>=1 and s.rom[e]==0 and a not in s.p.owner and a>0x100: return '"%s"'%s.rom[a:e].decode().replace('\n','\\n').replace('\r','\\r')
    def var(s,sp,a,n):
        suf={1:'',2:'_w',3:'_p',4:'_l'}.get(n,'_%d'%n)
        nm=s.n['X' if sp in'x' else 'C' if sp=='c' else 'D']
        if sp=='c': a|=s.bank
        if a in nm: return nm[a]+(suf if n>1 and not nm[a].endswith(suf) else '')
        if sp=='d' and a>=0x80: return D.SFR.get(a,'sfr%02X'%a)
        return '%s%0*X%s'%(sp,2 if sp=='d' else 4,a,suf)
    def e(s,x,p=0):
        t=x[0]
        if t=='k':
            v,n=x[1],x[2]
            if n==4:
                b=struct.pack('>I',v); f=struct.unpack('<f',b)[0]
                if v and 1e-6<abs(f)<1e9 and (b[3]&0x7F)>=0x35:
                    # a long such as 60 or 1000000 also reads as a float: take the shorter number
                    if v>=1<<24 or len(('%.7g'%f).replace('.','').replace('-','').strip('0'))<=len(str(v).strip('0')): return '%.7gf'%f
                return str(v) if v<100000 else '0x%08X'%v
            if n==3: return s.ptr(v)
            return str(v) if v<10 else '0x%0*X'%(2*n if n>1 else 2,v)
        if t=='r': return x[1]
        if t=='t': return x[1]
        if t=='m':
            if type(x[2]) is int: return s.var(x[1],x[2],x[3])
            return '%s[%s]%s'%(x[1],s.addr(x[2],x[1]),{1:'',2:'_w',3:'_p',4:'_l'}.get(x[3],''))
        if t=='bit': return s.pr.bit(x[1])
        if t=='zx': return s.e(x[1],p)
        if t=='byte': 
            n=size(x[1]); 
            return ('HI(%s)' if n==2 and x[2]==1 else 'LO(%s)' if x[2]==0 else 'BYTE%d(%%s)'%x[2])%s.e(x[1])
        if t=='cat':
            if len(x[1])==3 and isk(x[1][0]): return '%s:%s'%({2:'x',5:'c',4:'d',0:'d'}.get(x[1][0][1],'?'),s.e(comb(x[1][1:]),9))
            if all(y[0]=='r' for y in x[1]): return ''.join(y[1] for y in x[1])
            if len(x[1])==2 and size(x)==3:
                h,l=x[1]
                if isk(h): return {2:'x:',5:'c:'}.get(h[1],'ptr%d:'%h[1])+'(%s)'%s.addr(l,'c' if h[1]==5 else 'x')
                q=l[2] if l[0]=='op' and l[1]=='+' else None
                if h[0]=='m' and q and q[0]=='m' and q[1]==h[1] and q[3]==2 and (q[2]==h[2]+1 if type(h[2]) is int else q[2]==add(h[2],K(1,2),2)): return s.e(('m',h[1],h[2],3))+' + '+s.e(l[3],7)
            return '{'+','.join(s.e(y) for y in x[1])+'}'
        if t=='bitof': return '(%s >> %d & 1)'%(s.e(x[1],7),x[2]) if x[2]<7 else '(%s & 0x80)'%s.e(x[1],5)
        if t in('b7','b0','cy+','cy1'): return s.cx(s.cb(x))
        if t=='lt': 
            r='%s < %s'%(s.e(x[1],5),s.e(x[2],5))+(' /*signed*/' if x[3]=='s' else ' /*float*/' if x[3]=='f' else '')
            return '(%s)'%r if p>2 else r
        if t=='not': return s.cond(x,p)
        if t=='eq': return s.cond(x,p)
        if t in('call','fn'): return '%s(%s)'%(x[1],', '.join(s.e(y) for y in x[2]))
        if t=='op':
            pr={'*':8,'/':8,'%':8,'+':7,'-':7,'<<':6,'>>':6,'&':4,'^':3,'|':2}[x[1][0] if x[1][0] in'*/%+-&^|' else x[1]]
            if x[1]=='+' and isk(x[3]) and x[3][2]<=2 and x[3][1]>(1<<8*x[3][2])-(32 if x[3][2]==1 else 256): r='%s - %d'%(s.e(x[2],pr),(1<<8*x[3][2])-x[3][1])
            else: r='%s %s %s'%(s.e(x[2],pr),x[1],s.e(x[3],pr+1))
            return '(%s)'%r if p>pr else r
        return str(x)
    def ptr(s,v):
        t,a=v>>16,v&0xFFFF
        if t==5: return s.cstr(a,s.bank) or ('c:'+s.var('c',a,1))
        if t==2: return '&'+s.var('x',a,1)
        return '0x%06X'%v
    def addr(s,x,sp):
        if x[0]=='op' and x[1]=='+' and isk(x[3]) and x[3][1]>255: 
            nm=s.n['X' if sp=='x' else 'C'].get(x[3][1]|(s.bank if sp=='c' else 0))
            return '%s + %s'%(('&'+nm) if nm else '0x%04X'%x[3][1],s.e(x[2],7))
        if x[0]=='op' and x[1]=='+' and x[2][0]=='zx' and x[2][1][0]=='byte': x=add(trunc(x[2][1][1],2),x[3],2)
        return s.e(x)
    def cond(s,c,p=0,neg=False):
        if c[0]=='not': return s.cond(c[1],p,not neg)
        if c[0]=='eq':
            r='%s %s %s'%(s.e(c[1],5),'!=' if neg else '==',s.e(c[2],5)); return '(%s)'%r if p>2 else r
        if c[0]=='lt' and neg: 
            r='%s >= %s'%(s.e(c[1],5),s.e(c[2],5))+(' /*signed*/' if c[3]=='s' else ' /*float*/' if c[3]=='f' else ''); return '(%s)'%r if p>2 else r
        if c[0]=='k': return str(int(bool(c[1])!=neg))
        r=s.e(c,9); return '!'+r if neg else r
    def zero(s,a):
        """condition for a==0"""
        if isk(a): return K(int(a[1]==0))
        if a[0]=='fn' and a[1]=='~': return ('eq',a[2][0],K(0xFF))
        if a[0]=='op' and a[1] in('-','^') : return ('eq',a[2],a[3])
        if a[0]=='op' and a[1]=='+' and isk(a[3]): return ('eq',a[2],K(-a[3][1],a[4]))
        if a[0]=='op' and a[1]=='|':
            x,y=a[2],a[3]
            def sp(q):
                if q[0]=='op' and q[1] in'-^' and size(q)==1: return q[2],q[3]
                return q,K(0)
            for u,v in((x,y),(y,x)):
                (h,hk),(l,lk)=sp(u),sp(v); c=comb([h,l])
                if c[0]!='cat': 
                    k=comb([hk,lk]) 
                    if k[0]!='cat': return ('eq',c,k)
        return ('eq',a,K(0,size(a)))
    # ---- one function
    def lift(s,f):
        B,S=s.fn[f]; s.bank=f&0x10000; L,out=s.live(f); s.f=f
        pred=collections.defaultdict(list)
        for b,l in S.items():
            for x in l: pred[x].append(b)
        s.tn=0; body={}; states={}
        for b in sorted(B):
            pr=pred[b]
            if b!=f and len(pr)==1 and pr[0] in states and pr[0]!=b and pr[0]<b: st=dict(states[pr[0]][0]); push=states[pr[0]][1]; lp=list(states[pr[0]][2])
            else: st={r:('r',r) for r in REGS}; push=None; lp=[]
            s.st=st; s.out=[]; s.lp=lp; s.stk=[]; s.dps=0; s.spf={}
            for i in B[b][:-1]: s.ins(i,out[i.a])
            i=B[b][-1]; term=s.last(i,out[i.a],B,S[b],b)
            need=set()
            multi=[x for x in S[b] if len(pred[x])>1 or x<=b or x==f or (term and term[0]=='switch' and 0)]
            for x in multi: need|=L[x]
            for x in S[b]:
                if x not in multi and not(x>b and pred[x]==[b]): need|=L[x]
            s.flush(need,term)
            term=s.term
            states[b]=(dict(s.st),None,s.lp); body[b]=(s.out,term)
        return s.structure(f,B,S,body)
    def flush(s,need,term):
        s.term=term
        ch=[r for r in sorted(need) if s.st.get(r)!=('r',r)]
        if not ch: return
        chs=set(ch); 
        # old register values still needed by the condition
        if term and len(term)>1 and type(term[1]) is tuple:
            u=set(); uses(term[1],u)
            if u&chs: t=s.tmp(1); s.out.append(('set',t,term[1])); s.term=term=(term[0],('eqb',t))+term[2:]
        jobs=[]; left=set(ch)
        for g in (LONG,('R2','R1'),('R6','R7'),('R4','R5'),('R2','R3'),('DPH','DPL')):
            if set(g)<=left:
                c=comb([s.st[r] for r in g])
                if c[0]!='cat': jobs.append((g,c)); left-=set(g)
        for r in sorted(left): jobs.append(((r,),s.st[r]))
        while jobs:
            for k,(g,c) in enumerate(jobs):
                if not any((lambda q:(uses(c2,q),q)[1])(set())&set(g) for j,(g2,c2) in enumerate(jobs) if j!=k):
                    s.out.append(('set',('r',''.join(g)),c)); jobs.pop(k); break
            else:
                g,c=jobs[0]; t=s.tmp(size(c)); s.out.append(('set',t,c)); jobs[0]=(g,t)
        for r in ch: s.st[r]=('r',r)
    def tmp(s,n): s.tn+=1; return ('t','t%d'%s.tn,n)
    def g(s,r): return s.st[r]
    def emit(s,*x): s.out.append(x)
    def spill(s,live,f):
        rs=[r for r in REGS if r in live and reads(s.st[r],f)]
        left=set(rs)
        for g in (LONG,('R3','R2','R1'),('R2','R1'),('R6','R7'),('R4','R5'),('R2','R3'),('DPH','DPL')):
            if set(g)&left and set(g)<=set(live):
                c=comb([s.st[r] for r in g])
                if c[0]!='cat' and c[0]!='k':
                    c0=c[1] if c[0]=='zx' else c
                    t=s.tmp(size(c0)); s.emit('set',t,c0); n=len(g)
                    for k,r in enumerate(g): s.st[r]=byte(t,n-1-k)
                    left-=set(g)
        for r in sorted(left):
            c=s.st[r]
            for q,(e0,t) in list(s.done.items()) if 0 else []: pass
            t=s.tmp(1); s.emit('set',t,c)
            for q in left:
                if s.st[q]==c: s.st[q]=t
        s.lp=[x if not reads(x,f) else s.sp1(x) for x in s.lp]
    def sp1(s,x): t=s.tmp(size(x)); s.emit('set',t,x); return t
    def store(s,sp,a,v,live):
        if isk(a) if type(a) is tuple else False: a=a[1]
        n=size(v); c=type(a) is int
        def f(m):
            if m[0]=='bit': return sp=='d' and c and 0x20<=a<0x30 and m[1]<0x80 and 0x20+m[1]//8==a
            if m[1]!=sp: return False
            if c and type(m[2]) is int: return m[2]<a+n and a<m[2]+m[3]
            return not c and type(m[2]) is not int
        # join with earlier neighbouring stores
        s.spill(live,f)
        out=s.out
        def nxt(a,k): return a+k if type(a) is int else add(a,K(k,2),2)
        for back in range(1,5):
            if len(out)<back: break
            q=out[-back]
            if q[0]!='store': break
            if q[1]==sp and type(q[2])==type(a):
                qn=size(q[3]); new=None
                if nxt(q[2],qn)==a: new=(q[2],[byte(q[3],k) for k in range(qn-1,-1,-1)]+[byte(v,k) for k in range(n-1,-1,-1)])
                elif nxt(a,n)==q[2]: new=(a,[byte(v,k) for k in range(n-1,-1,-1)]+[byte(q[3],k) for k in range(qn-1,-1,-1)])
                if new and len(new[1])<=4:
                    j=comb(new[1])
                    if j[0]=='cat' and len(new[1])==3 and size(j)==3 and len(j[1])==2 and j[1][0][0] in('m','k'): out.pop(len(out)-back); out.append(('store',sp,new[0],j)); return
                    if len(new[1])==3 and isk(new[1][0]) and new[1][0][1] in(0,2,4,5) or j[0]!='cat' and not(j[0]=='zx' and size(j[1])<n) and not(j[0]=='k' and len(new[1])==3 and 0):
                        # nothing between may read it
                        out.pop(len(out)-back); out.append(('store',sp,new[0],j)); return
                    if j[0]=='zx': out.pop(len(out)-back); out.append(('store',sp,new[0],j)); return
        s.emit('store',sp,a,v)
    def dirg(s,v):
        if v<8: return s.st['R%d'%v]
        r={0xE0:'A',0xF0:'B',0x82:'DPL',0x83:'DPH',0x84:'DPL1',0x85:'DPH1'}.get(v)
        return s.st[r] if r else ('m','d',v,1)
    def dirs(s,v,x,live):
        r='R%d'%v if v<8 else {0xE0:'A',0xF0:'B',0x82:'DPL',0x83:'DPH',0x84:'DPL1',0x85:'DPH1'}.get(v)
        if r: s.st[r]=x
        elif v==0x86: s.dps=x[1]&1 if isk(x) else 0
        else: s.store('d',v,x,live)
    def src(s,t,i):
        if t=='A': return s.st['A']
        if t=='{imm}': return K(i.v['imm'])
        if t in('{dir}','{dsrc}'): return s.dirg(i.v[t[1:-1]])
        if t[0]=='@': return s.mem('i',s.st[t[1:]])
        return s.st[t]
    def mem(s,sp,a):
        if sp=='i': sp='d'
        if isk(a): 
            if sp=='d' and a[1]<8: return s.st['R%d'%a[1]]
            return ('m',sp,a[1],1)
        return ('m',sp,a,1)
    def dst(s,t,i,x,live):
        if t=='A': s.st['A']=x
        elif t in('{dir}','{ddst}'): s.dirs(i.v[t[1:-1]],x,live)
        elif t[0]=='@':
            a=s.st[t[1:]]
            if isk(a) and a[1]<8: s.st['R%d'%a[1]]=x
            else: s.store('d',a[1] if isk(a) else a,x,live)
        else: s.st[t]=x
    def dp(s): return ('DPH1','DPL1') if s.dps else ('DPH','DPL')
    def dptr(s): h,l=s.dp(); return comb([s.st[h],s.st[l]])
    def sdptr(s,e): h,l=s.dp(); s.st[h]=byte(e,1); s.st[l]=byte(e,0)
    def xaddr(s,r=None):
        a=s.dptr() if r is None else (K(s.st[r][1],2) if isk(s.st[r]) else ('zx',s.st[r],2))
        return a[1] if isk(a) else a
    def long(s): return comb([s.st[r] for r in LONG])
    def slong(s,e):
        for k,r in enumerate(LONG): s.st[r]=byte(e,3-k)
    def gptr(s,off=None):
        t=s.st['R3']; a=comb([s.st['R2'],s.st['R1']])
        if off is not None: a=add(a,off,2)
        return t,a
    def gmem(s,off,n):
        t,a=s.gptr(off)
        if isk(t) and t[1] in(2,5): return ('m','x' if t[1]==2 else 'c',a[1] if isk(a) else a,n)
        return ('fn','GP',(comb([t,byte(a,1),byte(a,0)]),),n) if 0 else ('m','*',comb([t,byte(a,1),byte(a,0)]),n)
    def gstore(s,off,v,live):
        m=s.gmem(off,size(v)); s.store(m[1],m[2],v,live)
    def pop(s): return s.lp.pop() if s.lp else ('t','pushed',4)
    def runtime(s,k,i,live):
        st=s.st; arg=k.split(':')[1] if ':' in k else None; k=k.split(':')[0]
        if k=='lpush': s.lp.append(s.long())
        elif k=='lpop': s.pop()
        elif k=='lquot': s.slong(s.pop())
        elif k in('ldx','ldc'): 
            a=s.dptr(); s.slong(('m',k[2],a[1] if isk(a) else a,4)); s.sdptr(add(a,K(3,2),2))
        elif k=='stx': a=s.dptr(); s.store('x',a[1] if isk(a) else a,s.long(),live); s.sdptr(add(a,K(3,2),2))
        elif k in('stk','stkg'):
            v=K(int.from_bytes(s.rom[i.a+i.n:i.a+i.n+4],'big'),4)
            if k=='stk': a=s.dptr(); s.store('x',a[1] if isk(a) else a,v,live)
            else: s.gstore(s.dptr(),v,live)
        elif k in('ldg','ldgo'): s.slong(s.gmem(s.dptr() if k=='ldgo' else None,4))
        elif k in('stg','stgo'): s.gstore(s.dptr() if k=='stgo' else None,s.long(),live)
        elif k in('gb','gbo'): st['A']=s.gmem(s.dptr() if k=='gbo' else None,1)
        elif k in('sgb','sgbo'): s.gstore(s.dptr() if k=='sgbo' else None,st['A'],live)
        elif k in('gw','gwo'): m=s.gmem(s.dptr() if k=='gwo' else None,2); st['B']=byte(m,1); st['A']=byte(m,0)
        elif k in('sgw','sgwo'): s.gstore(s.dptr() if k=='sgwo' else None,comb([st['A'],st['B']]),live)
        elif k=='off':
            x,y=st['A'],st['B']
            if isk(x): x,y=y,x
            s.sdptr(add(('op','*',x,K(y[1],2),2) if isk(y) else ('op','*',x,y,2),s.dptr(),2))
        elif k=='ldp': a=s.dptr(); m=('m','x',a[1] if isk(a) else a,3); st['R3']=byte(m,2);st['R2']=byte(m,1);st['R1']=byte(m,0)
        elif k=='stp': a=s.dptr(); s.store('x',a[1] if isk(a) else a,comb([st['R3'],st['R2'],st['R1']]),live)
        elif k in('imul','idiv','sdiv'):
            a=comb([st['R6'],st['R7']]); b=comb([st['R4'],st['R5']])
            if k=='imul': r=op('*',a,b,2); st['R6']=byte(r,1); st['R7']=byte(r,0)
            else:
                q=('op','/' if k=='idiv' else '/s',a,b,2); r=('op','%' if k=='idiv' else '%s',a,b,2)
                st['R6'],st['R7'],st['R4'],st['R5']=byte(q,1),byte(q,0),byte(r,1),byte(r,0)
        elif k=='fcmp' or k=='cmp':
            a=s.long(); b=s.pop(); st['C']=('lt',a,b,arg or ''); st['A']=('op','-',a,b,1)
        elif k=='neg': s.slong(('fn','neg',(s.long(),),4))
        elif k=='bin': 
            a=s.long(); b=s.pop(); fl=arg[0]=='f'; o=arg[-1]
            x,y=(b,a) if o in'/*+' else (a,b)
            s.slong(('op',o+('.' if fl else ''),x,y,4))
        elif k=='ldiv':
            a=s.long(); b=s.pop(); s.lp.append(('op','/',b,a,4)); s.slong(('op','%',b,a,4))
        elif k=='tof': s.slong(('fn','float',(s.long(),),4))
        elif k=='tofi': s.slong(('fn','float',(comb([st['R4'],st['R5']]),),4))
        elif k=='tofc': s.slong(('fn','float',(st['R4'],),4))
        elif k=='toi': s.slong(('fn','int',(s.long(),),4))
        elif k=='un': s.slong(('fn',arg,(s.long(),),4))
        elif k=='shr': s.slong(('op',arg or '>>',s.long(),st['R0'],4))
        elif k in('xinc','xadd'):
            a=s.dptr(); n=('zx',st['A'],2) if k=='xinc' else comb([st['B'],st['A']])
            a=a[1] if isk(a) else a; old=('m','x',a,2); v=add(old,trunc(n,2) if not isk(st['A']) or k=='xadd' else K(st['A'][1],2),2)
            s.store('x',a,v,live); st['B']=byte(old,1) if 0 else ('fn','?',(),1); st['A']=('fn','?',(),1)
        else: raise Exception(k)
    ARGS=[(LONG,),(('R6','R7'),('R7',)),(('R4','R5'),('R5',)),(('R3','R2','R1'),('R2','R3'),('R3',),('R1',),('R2',))]
    def call(s,i,live,t):
        U,Df=s.sum.get(t,((),())); left=set(U); args=[]
        for g in (LONG,('R6','R7'),('R4','R5'),('R3','R2','R1'),('R2','R3'),('DPH','DPL'),('DPH1','DPL1'),('R7',),('R6',),('R5',),('R4',),('R3',),('R2',),('R1',),('A',)):
            if set(g)<=left:
                if g==LONG and comb([s.st[r] for r in g])[0]=='cat': continue
                args.append(comb([s.st[r] for r in g])); left-=set(g)
        if 'R1' in U and 'R2' in U and 'R3' not in U and isk(s.st['R3']) and s.st['R3'][1] in(2,5):
            args=[a for a in args if a not in(s.st['R1'],s.st['R2'])]+[comb([s.st[r] for r in('R3','R2','R1')])]
        nm=s.pr.lab(t)
        s.spill([r for r in live if r not in Df],lambda m:m[1]!='c' if m[0]=='m' else True)
        ret=[r for r in s.retregs.get(t,()) if r in live]
        if nm=='sprintf': args=s.sprintf(args)
        rs=set(ret)
        if rs:
            if rs-{'R7'}==set(): n=1; m={'R7':0}
            elif rs<={'R6','R7'}: n=2; m={'R7':0,'R6':1}
            elif rs<=set(LONG): n=4; m={'R7':0,'R6':1,'R5':2,'R4':3}
            elif rs<={'R1','R2','R3'}: n=3; m={'R1':0,'R2':1,'R3':2}
            elif rs=={'C'}: n=1; m={'C':0}
            else: n=None
            for r in Df: s.st[r]=('r',r)
            if n: 
                x=s.tmp(n); s.emit('set',x,('call',nm,tuple(args),n))
                for r in m:
                    if r in Df: s.st[r]=byte(x,m[r])
            else: s.emit('call',nm,args)
        else:
            for r in Df: s.st[r]=('r',r)
            s.emit('call',nm,args)
    def sprintf(s,args):
        a={}
        while s.out and s.out[-1][0]=='store' and s.out[-1][1]=='x' and type(s.out[-1][2]) is int and 0x3E4D<=s.out[-1][2]<0x3E80 or (s.out and s.out[-1][0]=='set' and s.out[-1][1][0]=='t' and any(q[0]=='store' and q[1]=='x' and type(q[2]) is int and 0x3E4D<=q[2]<0x3E80 for q in s.out[-6:]) and 0):
            q=s.out.pop(); a[q[2]]=q[3]
        by={}
        for k,v in a.items():
            for j in range(size(v)): by[k+j]=byte(v,size(v)-1-j)
        if not all(0x3E4D+j in by for j in range(3)): return args+[a[k] for k in sorted(a)]
        f=comb([by[0x3E4D+j] for j in range(3)]); args.append(f); q=0x3E50; txt=None
        if isk(f): txt=s.cstr(f[1]&0xFFFF,s.bank)
        for m in re.finditer(r'%[-+ 0#*.0-9]*([bBlL]?)([a-zA-Z%])',txt or ''):
            c=m[2].lower()
            if c=='%': continue
            n=1 if m[1] in('b','B') or c=='c' else 4 if m[1] or c in 'feg' else 3 if c in 'sp' else 2
            if all(q+j in by for j in range(n)): args.append(comb([by[q+j] for j in range(n)]))
            else: args.append(('t','?',1))
            q+=n
        if not txt: args+=[by[j] for j in sorted(by) if j>=q]
        return args
    def ins(s,i,live):
        st=s.st; o=i.op; m=i.m; a=[x.strip() for x in i.f.split(',')] if i.f else []
        if m=='NOP': return
        if m in('LCALL','ACALL'):
            t=target(i)
            if t in s.rt: s.runtime(s.rt[t],i,live)
            else: s.call(i,live,t)
            return
        if m=='MOV':
            if o==0x90: s.sdptr(K(i.v['imm16'],2))
            elif a[0]=='C': st['C']=s.bitg(i.v['bit'])
            elif a[1]=='C': s.bits(i.v['bit'],st['C'],live)
            else: s.dst(a[0],i,s.src(a[1],i),live)
        elif m=='ADD': x,y=st['A'],s.src(a[1],i); st['A']=add(x,y,1); st['C']=('cy+',x,y)
        elif m=='ADDC':
            x,y,c=st['A'],s.src(a[1],i),st['C']
            if c[0]=='cy+' and [comb([x,byte(c[1],size(c[1])-1)])[0],comb([y,byte(c[2],size(c[2])-1)])[0]].count('cat')>[comb([y,byte(c[1],size(c[1])-1)])[0],comb([x,byte(c[2],size(c[2])-1)])[0]].count('cat'): x,y=y,x
            if c[0]=='cy+':
                n=size(c[1])+1; X=comb([x]+[byte(c[1],k) for k in range(n-2,-1,-1)]); Y=comb([y]+[byte(c[2],k) for k in range(n-2,-1,-1)])
                r=add(X,Y,n); st['A']=byte(r,n-1); st['C']=('cy+',X,Y)
            elif isk(c): st['A']=add(add(x,y,1),K(c[1]),1); st['C']=('cy+',x,y)
            else: st['A']=('op','+',add(x,y,1),('fn','CY',(s.cb(c),),1),1); st['C']=('fn','carry',(x,y),1)
        elif m=='SUBB':
            x,y,c=st['A'],s.src(a[1],i),st['C']
            if isk(c) and c[1]==0: st['A']=sub(x,y,1); st['C']=s.mklt(x,y)
            elif isk(c): st['A']=add(sub(x,y,1),K(-1),1); st['C']=('not',s.mklt(y,x)); st['C']=('cy1',x,y)
            elif c[0]=='lt' and c[3]!='f' or c[0]=='cy1':
                n=size(c[1])+1; X=comb([x]+[byte(c[1],k) for k in range(n-2,-1,-1)]); Y=comb([y]+[byte(c[2],k) for k in range(n-2,-1,-1)])
                if c[0]=='lt': r=sub(X,Y,n); st['A']=byte(r,n-1); st['C']=s.mklt(X,Y)
                else: st['A']=('fn','?',(),1); st['C']=('cy1',X,Y)
            else: st['A']=('op','-',sub(x,y,1),('fn','CY',(s.cb(c),),1),1); st['C']=('fn','borrow',(x,y),1)
        elif m in('ORL','ANL','XRL'):
            k={'ORL':'|','ANL':'&','XRL':'^'}[m]
            if a[0]=='C':
                b=s.bitg(i.v.get('bit',i.v.get('nbit'))); b=('not',b) if 'nbit' in i.v else b
                st['C']=('fn','OR' if m=='ORL' else 'AND',(s.cb(st['C']),b),1)
            else: s.dst(a[0],i,op(k,s.src(a[0],i),s.src(a[1],i),1),live)
        elif m in('INC','DEC'):
            if a[0]=='DPTR': s.sdptr(add(s.dptr(),K(1,2),2))
            else: s.dst(a[0],i,add(s.src(a[0],i),K(1 if m=='INC' else -1),1),live)
        elif m=='CLR':
            if a[0]=='A': st['A']=K(0)
            elif a[0]=='C': st['C']=K(0)
            else: s.bits(i.v['bit'],K(0),live)
        elif m=='SETB':
            if a[0]=='C': st['C']=K(1)
            else: s.bits(i.v['bit'],K(1),live)
        elif m=='CPL':
            if a[0]=='A': st['A']=('fn','~',(st['A'],),1) if not isk(st['A']) else K(~st['A'][1])
            elif a[0]=='C': st['C']=('not',s.cb(st['C']))
            else: s.bits(i.v['bit'],('not',s.bitg(i.v['bit'])),live)
        elif m=='SWAP': x=st['A']; st['A']=('fn','swap',(x,),1)
        elif m in('RL','RR'): 
            x=st['A']
            if x[0]=='fn' and x[1]=='r'+('l' if m=='RL' else 'r'): st['A']=('fn',x[1],(x[2][0],K(x[2][1][1]+1)),1)
            else: st['A']=('fn','r'+('l' if m=='RL' else 'r'),(x,K(1)),1)
        elif m in('RLC','RRC'):
            x,c=st['A'],st['C']
            if m=='RLC':
                st['C']=('b7',x)
                if isk(c) and c[1]==0: st['A']=op('*',x,K(2),1)
                elif c[0]=='cy+' and c[1]==c[2]: e=op('*',comb([x,c[1]]),K(2,size(c[1])+1),size(c[1])+1); st['A']=byte(e,size(c[1]))
                elif c[0]=='b7': e=op('*',comb([x,c[1]]),K(2,2),2) if size(c[1])==1 else None; st['A']=byte(e,1) if e else ('fn','rlc',(x,),1)
                else: st['A']=('fn','rlc',(x,s.cb(c)),1)
            else:
                st['C']=('b0',x)
                if isk(c) and c[1]==0: st['A']=op('>>',x,K(1),1)
                elif c[0]=='b0': st['A']=byte(('op','>>',comb([c[1],x]),K(1),2),0)
                else: st['A']=('fn','rrc',(x,s.cb(c)),1)
        elif m=='MUL':
            x,y=st['A'],st['B']
            if isk(x): x,y=y,x
            r=('op','*',x,K(y[1],2) if isk(y) else y,2) if not(isk(x) and isk(y)) else K(x[1]*y[1],2); st['A']=byte(r,0) ; st['B']=byte(r,1); st['C']=K(0)
            if r[0]=='op': st['A']=('byte',r,0); st['B']=('byte',r,1)
        elif m=='DIV': x,y=st['A'],st['B']; st['A']=('op','/',x,y,1); st['B']=('op','%',x,y,1); st['C']=K(0)
        elif m=='XCH': x=st['A']; y=s.src(a[1],i); st['A']=y; s.dst(a[1],i,x,live)
        elif m=='XCHD': st['A']=('fn','xchd',(st['A'],),1)
        elif m=='DA': st['A']=('fn','da',(st['A'],),1)
        elif m=='MOVX':
            sfr=None
            if a[0]=='A': st['A']=s.mem('x',(lambda q:K(q,2) if type(q) is int else q)(s.xaddr(None if 'DPTR' in i.f else a[1][1:])))
            else: s.store('x',s.xaddr(None if 'DPTR' in i.f else a[0][1:]),st['A'],live)
        elif m=='MOVC':
            if 'PC' in i.f: ad=add(('zx',st['A'],2),K(i.a+1,2),2)
            else: ad=add(s.dptr(),('zx',st['A'],2) if not isk(st['A']) else K(st['A'][1],2),2)
            st['A']=('m','c',ad[1] if isk(ad) else ad,1)
        elif m=='PUSH': s.stk.append(s.dirg(i.v['dir']))
        elif m=='POP': s.dirs(i.v['dir'],s.stk.pop() if s.stk else ('fn','POP',(),1),live)
        else: s.emit('asm',s.pr.text(i))
    def mklt(s,x,y):
        n=size(x)
        hx,hy=byte(x,n-1),byte(y,n-1)
        def fl(h):
            if isk(h): return K(h[1]^0x80)
            if h[0]=='op' and h[1]=='^' and h[3]==K(0x80): return h[2]
        if not(isk(hx) and isk(hy)):
            a,b=fl(hx),fl(hy)
            if a and b: return ('lt',comb([a]+[byte(x,k) for k in range(n-2,-1,-1)]),comb([b]+[byte(y,k) for k in range(n-2,-1,-1)]),'s')
        return ('lt',x,y,'')
    def cb(s,c):
        """carry as a condition"""
        if c[0]=='cy1':
            q=s.mklt(c[2],c[1]); return ('not',q)
        if c[0]=='b7': 
            x=c[1]; return ('bitof',x,7)
        if c[0]=='b0': return ('bitof',c[1],0)
        if c[0]=='cy+': return ('fn','carry',(c[1],c[2]),1)
        return c
    def bitg(s,b):
        if b==0xD7: return s.cb(s.st['C'])
        q=b&0xF8
        if q==0xE0: return ('bitof',s.st['A'],b&7)
        if q==0xF0: return ('bitof',s.st['B'],b&7)
        return ('bit',b)
    def bits(s,b,v,live):
        q=b&0xF8
        if b==0xD7: s.st['C']=v; return
        if q in(0xE0,0xF0):
            r='A' if q==0xE0 else 'B'; m=1<<(b&7)
            if isk(v): s.st[r]=op('|',s.st[r],K(m),1) if v[1] else op('&',s.st[r],K(~m),1)
            else: s.st[r]=('fn','setbit%d'%(b&7),(s.st[r],s.cb(v)),1)
            return
        s.spill(live,lambda m:(m[0]=='bit' and m[1]==b) or (m[0]=='m' and m[1]=='d' and type(m[2]) is int and b<0x80 and m[2]==0x20+b//8))
        s.emit('bit',b,s.cb(v))
    def last(s,i,live,B,S,b):
        t=target(i); m=i.m; st=s.st; nx=i.a+i.n
        if m in('LCALL','ACALL') and t in s.p.ccase: return ('switch',st['A'],s.p.tables[nx])
        if m=='RET':
            r=s.retregs.get(s.f,set()); e=None
            for g in (LONG,('R3','R2','R1'),('R6','R7'),('R7',),('C',)):
                if r and set(g)==r or (g in(LONG,('R6','R7')) and r and r<=set(g) and len(r)>1): e=comb([st[x] for x in g]); break
            return ('ret',s.cb(e) if e else None)
        if m=='RETI': return ('ret',('t','/*RETI*/',1))
        if i.op==0x73: return ('jmpa',add(s.dptr(),('zx',st['A'],2),2),S)
        if m in('LJMP','AJMP','SJMP'):
            if t in s.p.funcs and t not in B:
                if t in s.rt:
                    if s.rt[t].split(':')[0]!='sw': s.runtime(s.rt[t],i,s.retregs.get(s.f,set())|set(REGS)); return ('ret',None)
                s.call(i,s.retregs.get(s.f,set()),t); r=s.retregs.get(s.f,set())
                e=None
                for g in (LONG,('R6','R7'),('R7',),('C',)):
                    if set(g)==r: e=comb([st[x] for x in g])
                return ('ret',e)
            return ('goto',t)
        def cj(c): 
            if t in s.p.funcs and t not in B: return ('if',c,('fn',t),nx)
            return ('if',c,t,nx)
        if m=='JZ': return cj(s.zero(st['A']))
        if m=='JNZ': return cj(('not',s.zero(st['A'])))
        if m=='JC': return cj(s.cb(st['C']))
        if m=='JNC': return cj(('not',s.cb(st['C'])))
        if m=='JB': return cj(s.bitg(i.v['bit']))
        if m=='JNB': return cj(('not',s.bitg(i.v['bit'])))
        if m=='JBC': s.emit('note','test and clear'); return cj(s.bitg(i.v['bit']))
        if m=='CJNE':
            a=[x.strip() for x in i.f.split(',')]; x,y=s.src(a[0],i),s.src(a[1],i); st['C']=s.mklt(x,y); return cj(('not',('eq',x,y)))
        if m=='DJNZ':
            a=[x.strip() for x in i.f.split(',')]; x=add(s.src(a[0],i),K(-1),1); s.dst(a[0],i,x,live|set(B and REGS))
            x=s.src(a[0],i) if a[0]!='{dir}' else ('m','d',i.v['dir'],1) if i.v['dir']>7 else x
            return cj(('not',('eq',x,K(0))) if not(x[0]=='op' and isk(x[3])) else ('not',('eq',x,K(0))))
        s.ins(i,live); return ('goto',S[0]) if S else ('ret',None)
    # ---- structure
    def stmt(s,q):
        k=q[0]
        if k=='set': 
            c=q[2]
            return '%s = %s;'%(s.e(q[1]),s.cx(c))
        if k=='store':
            n=size(q[3])
            if type(q[2]) is int: l=s.var(q[1],q[2],n)
            elif q[1]=='*': l='*(%s)%s'%(s.e(q[2]),{1:'',2:'_w',4:'_l'}.get(n,''))
            else: l='%s[%s]%s'%(q[1],s.addr(q[2],q[1]),{1:'',2:'_w',3:'_p',4:'_l'}.get(n,''))
            v=q[3]
            if n==3 and v[0]=='cat' : v=s.e(v)
            else: v=s.e(v)
            if type(q[2]) is int and v.startswith(l+' + ') : return '%s += %s;'%(l,v[len(l)+3:]) if v!=l+' + 1' else l+'++;'
            if v==l+' - 1': return l+'--;'
            return '%s = %s;'%(l,v)
        if k=='bit': return '%s = %s;'%(s.pr.bit(q[1]),s.cx(q[2]))
        if k=='call': return '%s(%s);'%(q[1],', '.join(s.e(x) for x in q[2]))
        if k=='asm': return '/* %s */'%q[1]
        if k=='note': return '/* %s */'%q[1]
        return str(q)
    def cx(s,c):
        if c[0] in('lt','not','eq','bit','bitof'): return s.cond(c)
        return s.e(c)
    def structure(s,f,B,S,body):
        order=sorted(B); idx={b:k for k,b in enumerate(order)}; lines=[]; used=set(); alias={}; conds={}
        loops={}
        for b in order:
            for t in S[b]:
                if t<=b: loops[t]=max(loops.get(t,t),b)
        def out(d,t,b=None): lines.append((d,t,b))
        def fw(x):
            i=B[x][0] if x in B else None
            return target(i) if i is not None and i.m=='LJMP' and target(i) in B else x
        def go(t,d,nxt,brk,cont,neg=None):
            """text of a jump to t"""
            if t==nxt: return None
            if t==brk: return 'break;'
            if t==cont: return 'continue;'
            used.add(t); return 'goto L%04X;'%t
        def seq(i,j,d,nxt,brk,cont,skip=None):
            """blocks i..j-1; nxt is the block that follows them"""
            while i<j:
                b=order[i]
                if b in loops and b!=skip and idx[loops[b]]<j:
                    e=idx[loops[b]]+1; after=order[e] if e<len(order) else None
                    out(d,'while (1) {',b); seq(i,e,d+1,b,after,b,b)
                    out(d,'}')
                    if e==j and after is not None:
                        g=go(after,d,nxt,brk,cont); g and out(d,g)
                    i=e
                    # falling out of the loop end
                    continue
                st,term=body[b]
                out(d,None,b)
                for q in st: out(d,s.stmt(q))
                follow=order[i+1] if i+1<j else nxt
                k=term[0]
                if k=='ret':
                    e=term[1]
                    out(d,'return%s;'%(' '+s.cx(e) if e else '')) if not(i+1==len(order) and not e) else None
                elif k=='goto':
                    g=go(term[1],d,follow,brk,cont)
                    if g: out(d,g)
                elif k=='jmpa':
                    out(d,'goto *(%s);'%s.e(term[1]) if not term[2] else 'switch_jump (%s) { %s }'%(s.e(term[1]),' '.join('goto L%04X;'%fw(x) for x in term[2]))); used.update(fw(x) for x in term[2])
                elif k=='switch':
                    out(d,'switch (%s) {'%s.e(term[1])); by=collections.OrderedDict()
                    for v,t in term[2]: by.setdefault(t,[]).append(v)
                    for t,v in by.items():
                        used.add(t); out(d+1,'%s goto L%04X;'%(' '.join('default:' if x is None else 'case %s:'%(repr(chr(x)) if 32<x<127 else '0x%02X'%x) for x in v),t))
                    out(d,'}')
                elif k=='if':
                    c,t,nx=term[1],term[2],term[3]; last=i+1==j
                    if c[0]=='eqb': cs=c[1][1]; ncs='!'+cs
                    else: cs=s.cond(c); ncs=s.cond(c,0,True)
                    conds[b]=(cs,ncs,t,nx)
                    if type(t) is tuple:
                        out(d,'if (%s) return %s();'%(cs,s.pr.lab(t[1])))
                        if nx!=follow:
                            g=go(nx,d,follow,brk,cont); g and out(d,g)
                    else:
                        if nx!=(order[i+1] if i+1<len(order) else None): 
                            g=go(t,d,None,brk,cont); out(d,'if (%s) %s'%(cs,g)); g=go(nx,d,follow,brk,cont); g and out(d,g)
                        else:
                            T=idx.get(t,-1)
                            if t==nxt: T=j
                            elif T==j: T=-1     # the text would go on at nxt, not at t
                            simple=go(t,d,None,brk,cont) if (t in(brk,cont)) else None
                            if last and t==nxt and nx==brk: out(d,'if (%s) break;'%ncs); i+=1; continue
                            if simple and t!=follow: out(d,'if (%s) %s'%(cs,simple))
                            elif i<T<=j and T>i+1 and not any(q in loops and q!=skip and idx[loops[q]]>=T for q in order[i+1:T]):
                                # if block, maybe with else
                                lastb=order[T-1]; lt_=body[lastb][1]; el=None
                                if lt_[0]=='goto' and T<j:
                                    q=lt_[1]; E=j if q==nxt else idx.get(q,-1) if idx.get(q,-1)!=j else -1
                                    if T<E<=j and q not in(brk,cont) and not any(z in loops and idx[loops[z]]>=E for z in order[T:E]): el=E
                                if el:
                                    fo=order[el] if el<j else nxt
                                    out(d,'if (%s) {'%ncs); q=len(lines); seq(i+1,T,d+1,fo,brk,cont)
                                    if any(l[1] for l in lines[q:]): out(d,'} else {')
                                    else:
                                        for l in lines[q:]: alias[l[2]]=fo
                                        lines[q-1:]=[(d,'if (%s) {'%cs,None)]
                                    seq(T,el,d+1,fo,brk,cont); out(d,'}'); i=el; continue
                                fo=order[T] if T<j else nxt
                                out(d,'if (%s) {'%ncs); seq(i+1,T,d+1,fo,brk,cont); out(d,'}'); i=T; continue
                            else:
                                g=go(t,d,follow if False else None,brk,cont)
                                if t!=nx: out(d,'if (%s) %s'%(cs,g))
                            if last and nx!=nxt: g=go(nx,d,nxt,brk,cont); g and out(d,g)
                i+=1
        seq(0,len(order),1,None,None,None)
        for k in alias:
            while alias[k] in alias: alias[k]=alias[alias[k]]
        if alias:
            lines=[(d,t and re.sub(r'goto L([0-9A-F]+);',lambda m:'goto L%04X;'%(alias.get(int(m[1],16)) or int(m[1],16)),t),b) for d,t,b in lines]
            used={alias.get(x) or x for x in used}
        s.check(f,lines,body,conds,alias,fw)
        r=[]; pend=None; seen=set()
        for d,t,b in lines:
            if b is not None and b in used and b not in seen: r.append('L%04X:'%b); seen.add(b)
            if t: r.append('  '*d+t)
        return r
    def check(s,f,lines,body,conds,alias,fw):
        """read the text back: every block must lead to the same blocks as in the program"""
        L=[l for l in lines if l[1] or l[2] is not None]; close={}; opn={}; st=[]; els={}
        for i,(d,t,b) in enumerate(L):
            if not t: continue
            if t=='} else {': els[st[-1]]=i; opn[i]=st[-1]
            elif t.endswith('{') and not t.startswith('/*'): st.append(i)
            elif t=='}': o=st.pop(); close[o]=i; opn[i]=o
        def encl(i):
            n=0
            while i>=0:
                i-=1
                t=L[i][1]
                if t=='}': n+=1
                elif t and t.endswith('{') and t!='} else {' and not t.startswith('/*'):
                    if n: n-=1
                    elif t=='while (1) {': return i
        first={}
        for i,(d,t,b) in enumerate(L):
            if b is not None and t is None: first.setdefault(b,i)
        def run(i):
            n=0
            while i<len(L):
                n+=1
                if n>2000: return 'loop'
                d,t,b=L[i]
                if t is None: return b
                if t=='while (1) {': i+=1; continue
                if t=='}': o=opn[i]; i=o if L[o][1]=='while (1) {' else i+1; continue
                if t=='} else {': i=close[opn[i]]+1; continue
                m=re.match(r'if \((.*)\) (\{|break;|continue;|goto L([0-9A-F]+);|return .*)$',t)
                if m:
                    if m[2]=='{': return ('if',m[1],run(i+1),run((els.get(i) or close[i])+1))
                    return ('if',m[1],jump(m[2],i),run(i+1))
                if t=='break;' or t=='continue;' or t.startswith('goto L') or t.startswith('return') or t.startswith('goto *') or t.startswith('switch'): return jump(t,i)
                i+=1
            return 'ret'
        def jump(t,i):
            if t=='break;': return run(close[encl(i)]+1)
            if t=='continue;': return run(encl(i))
            if t.startswith('goto L'): return int(t[6:-1],16)
            return 'ret'
        al=lambda x:alias.get(x) or x if type(x) is int else 'ret'
        for b in body:
            if b in alias: continue
            term=body[b][1]
            if b not in first: s.bad.append((f,b,'missing')); continue
            r=run(first[b]+1)
            if term[0]=='goto': ok=r==al(term[1])
            elif term[0]=='if':
                cs,ncs,t,nx=conds[b]; t,nx=al(t),al(nx)
                ok=type(r) is tuple and ((r[1]==cs and (r[2],r[3])==(t,nx)) or (r[1]==ncs and (r[2],r[3])==(nx,t))) or t==nx==r
            else: ok=type(r) is not int
            if not ok: s.bad.append((f,b,term[0],[hex(x) if type(x) is int else x for x in (conds[b][2:] if b in conds else term[1:2])],r))
    def write(s,fo):
        s.bad=[]
        s.returns(); 
        for f in sorted(s.fn):
            if f in s.rt or f in s.skip: continue
            try: r=s.lift(f)
            except RecursionError as x: r=['  /* not lifted: %r */'%x]
            U=s.sum[f][0]; left=set(U); a=[]
            for g in (LONG,('R6','R7'),('R4','R5'),('R3','R2','R1'),('R2','R3'),('DPH','DPL'),('R7',),('R6',),('R5',),('R4',),('R3',),('R2',),('R1',),('R0',),('A',),('B',),('C',)):
                if set(g)<=left: a.append(''.join(g)); left-=set(g)
            c=sorted(s.p.calls.get(f,())); nm=s.pr.lab(f); cm=s.com.get(('C',f))
            fo.write('\n/* %05X%s%s */\n'%(f,'  '+cm if cm else '','  called from '+' '.join('%04X'%x for x in c[:8])+(' and %d more'%(len(c)-8) if len(c)>8 else '') if c else ''))
            rr=s.retregs.get(f,set()); rt='void' if not rr else ''.join(sorted(rr))
            fo.write(s.parts('%s %s(%s)\n{\n%s\n}\n'%(rt,nm,', '.join(a),'\n'.join(r)),f&0x10000))
    def parts(s,t,bank):
        """x1F42 has a name and x1F43 has none: show the second as name[1] (up to 3 bytes on).
        Constants in the program that have a name are shown by name too."""
        def g(m):
            a=int(m[2],16)
            for i in range(9):
                q=s.n['C'].get(a-i|bank,'')
                if q.startswith('tab_'): return m[1]+(q if not i else '%s + %d'%(q,i))
            return m[0]
        t=re.sub(r'(c\[)0x([0-9A-F]{4})\b',g,t); t=re.sub(r'(\bc:)c([0-9A-F]{4})\b',g,t)
        def f(m):
            k=m[1].upper(); a=int(m[2],16)
            for i in range(4):
                if a-i in s.n[k]: return '%s[%d]%s'%(s.n[k][a-i],i,m[3] or '')
            return m[0]
        return re.sub(r'\b([xd])((?<=x)[0-9A-F]{4}|(?<=d)[0-9A-F]{2})(_w|_l|_p)?\b',f,t)

def main():
    ap=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('rom'); ap.add_argument('out'); ap.add_argument('--names'); ap.add_argument('--rt',required=True); ap.add_argument('--entry',nargs='*',default=[])
    ap.add_argument('--inline',nargs='*',default=[]); ap.add_argument('--ccase',nargs='*',default=[]); ap.add_argument('--skip',nargs='*',default=[],help='address ranges of the runtime to leave out')
    o=ap.parse_args(); rom=open(o.rom,'rb').read(); sys.setrecursionlimit(20000)
    p=Program(rom,{int(x.split('=')[0],16):int(x.split('=')[1]) for x in o.inline},[int(x,16) for x in o.ccase])
    n,com=load_names(o.names)
    for e in o.entry: p.follow(int(e,16))
    for a in sorted(n['C']):
        if n['C'][a][:4] not in('str_','tab_','dat_') and a not in p.code: p.follow(a)
    rt={}
    for l in open(o.rt):
        q=l.split('#')[0].split()
        if len(q)>=2: rt[int(q[0],16)]=q[1]
    s=Lift(p,n,com,rt); s.skip=set()
    for r in o.skip:
        a,b=(int(x,16) for x in r.split('-')); s.skip|={f for f in p.funcs if a<=f<=b}
    with open(o.out,'w') as f: f.write('/* made by Tools/m8051lift.py, see there for the notation */\n'); s.write(f)
    print('control flow check: %d wrong'%len(s.bad)); [print(' ',hex(b[0]),hex(b[1]),*b[2:]) for b in s.bad[:40]]
if __name__=='__main__': main()
