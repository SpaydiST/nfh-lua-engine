import sys,struct
from vt import *
def runs78(va):
    r=va-0x400000;s=r
    while lo<=a.u32(s-4)-0x400000<hi:s-=4
    e=r
    while lo<=a.u32(e)-0x400000<hi:e+=4
    return s,e
tgts=[('4e4590',212),('4e48f0',54),('4e6cc8',135),('4efb74',30)]
for x,n in tgts:
    s=int(x,16)-0x400000
    cs=[cands(a.u32(s+4*i)-0x400000) for i in range(n)]
    known=[i for i,c in enumerate(cs) if c]
    best=[]
    for delta in range(-0x20000,0x20000,4):
        t=s+delta
        try: ok=sum(1 for i in known if (b.u32(t+4*i)-0x400000) in cs[i])
        except: continue
        best.append((ok,delta))
    best.sort(reverse=True)
    print(x,'n',n,'known',len(known),[(o,hex(d),hex(s+d+0x400000)) for o,d in best[:3]],flush=True)
