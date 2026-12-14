import json,struct,sys
from pemap import *
G78="C:/Users/belig/Documents/NFHTEST/bin/game.exe";G84="C:/Users/belig/Documents/NFHTEST/bin84/game.exe"
a=PE(G78);b=PE(G84)
lo,hi=a.rva_range();lo4,hi4=b.rva_range()
cache={}
def cands(rva,n=120):
    if rva in cache:return cache[rva]
    sa=seq(a,rva,n)
    _,res=best(G78,G84,rva,n=n,top=200)
    top=res[0][0] if res else 0
    c={r for l,r in res if l>=max(8,top-1)} if top>=min(len(sa),12) else set()
    cache[rva]=c;return c
def slots78(va,maxn=40):
    out=[];r=va-0x400000
    for i in range(maxn):
        try:v=a.u32(r+4*i)
        except:break
        t=v-0x400000
        if lo<=t<hi: out.append(t)
        else: break
    return out
# 84 data sections
dsecs=[(nm,va,rs,rp) for nm,vs,va,rs,rp in b.secs if not nm.startswith(b'.text') and rs]
def find84(va):
    s=slots78(va)
    if len(s)<2: return s,[]
    cs=[cands(x) for x in s]
    res=[]
    for nm,sva,rs,rp in dsecs:
        d=b.d[rp:rp+rs]
        for k in range(0,rs-4*len(s),4):
            ok=0;tot=len(s)
            for i,c in enumerate(cs):
                v=struct.unpack_from('<I',d,k+4*i)[0]-0x400000
                if v in c: ok+=1
            if ok>=max(2,int(tot*0.8)): res.append((ok,tot,sva+k))
    res.sort(reverse=True);return s,res[:3]
if __name__=='__main__':
    for x in sys.argv[1:]:
        va=int(x,16);s,res=find84(va)
        print(hex(va),'slots',len(s),[(o,t,hex(r)) for o,t,r in res])
