"""PKWARE DCL 'implode' decompressor (format as in zlib contrib/blast)."""
def rep(l):
    r=[]
    for b in l: r+= [b&15]*((b>>4)+1)
    return r
LIT=[11,124,8,7,28,7,188,13,76,4,10,8,12,10,12,10,8,23,8,9,7,6,7,8,7,6,55,8,23,24,12,11,7,9,11,12,6,7,22,5,7,24,6,11,9,6,7,22,7,11,38,7,9,8,25,11,8,11,9,12,8,12,5,38,5,38,5,11,7,5,6,21,6,10,53,8,7,24,10,27,44,253,253,253,252,252,252,13,12,45,12,45,12,61,12,45,44,173]
LEN=[2,35,36,53,38,23]; DIST=[2,20,53,230,247,151,248]
BASE=[3,2,4,5,6,7,8,9,10,12,16,24,40,72,136,264]; EXT=[0]*8+[1,2,3,4,5,6,7,8]
def huff(l):
    l=rep(l); cnt=[0]*16
    for x in l: cnt[x]+=1
    off=[0]*16
    for i in range(1,15): off[i+1]=off[i]+cnt[i]
    sym=[0]*len(l)
    for i,x in enumerate(l):
        if x: sym[off[x]]=i; off[x]+=1
    return cnt,sym
def blast(d,pos=0):
    lc,dc,sc=huff(LEN),huff(DIST),huff(LIT); buf=0;n=0;p=pos;out=bytearray()
    def bits(k):
        nonlocal buf,n,p
        while n<k: buf|=d[p]<<n; p+=1; n+=8
        v=buf&((1<<k)-1); buf>>=k; n-=k; return v
    def dec(h):
        cnt,sym=h; code=first=index=0
        for l in range(1,16):
            code|=bits(1)^1; c=cnt[l]
            if code<first+c: return sym[index+code-first]
            index+=c; first=(first+c)<<1; code<<=1
        raise ValueError('code')
    lit=bits(8); di=bits(8)
    if lit>1 or not 4<=di<=6: raise ValueError('header')
    while 1:
        if bits(1):
            s=dec(lc); ln=BASE[s]+bits(EXT[s])
            if ln==519: break
            sh=2 if ln==2 else di
            dist=(dec(dc)<<sh)+bits(sh)+1
            if dist>len(out): raise ValueError('dist')
            for _ in range(ln): out.append(out[-dist])
        else: out.append(dec(sc) if lit else bits(8))
    return bytes(out),p
if __name__=='__main__':
    import sys
    d=b''.join(open(f,'rb').read() for f in sys.argv[2:]); p=0;k=0
    while p<len(d)-2:
        if d[p]>1 or not 4<=d[p+1]<=6:
            q=p
            while p<len(d)-2 and not(d[p]<=1 and 4<=d[p+1]<=6): p+=1
        try: o,e=blast(d,p)
        except (ValueError,IndexError) as x: p+=1; continue
        if len(o)>20: print(k,hex(p),hex(e),len(o),o[:16]); open(sys.argv[1]+'/%03d.bin'%k,'wb').write(o); k+=1
        p=e
