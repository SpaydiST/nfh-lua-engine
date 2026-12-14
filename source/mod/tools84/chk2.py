import sys
from vt import *
def runs78(va):
    r=va-0x400000
    # extent of run of text pointers around r
    s=r
    while lo<=a.u32(s-4)-0x400000<hi:s-=4
    e=r
    while lo<=a.u32(e)-0x400000<hi:e+=4
    return s,e
for x in ['4e4758','4e48fc','4e4908','4e4968','4e4974','4e6cc8','4e6e6c','4efb88']:
    va=int(x,16);s,e=runs78(va);n=(e-s)//4;idx=(va-0x400000-s)//4
    cs=[cands(a.u32(s+4*i)-0x400000) for i in range(n)]
    res=[]
    for nm,sva,rs,rp in dsecs:
        d=b.d[rp:rp+rs]
        for k in range(0,rs-4*n,4):
            ok=sum(1 for i,c in enumerate(cs) if struct.unpack_from('<I',d,k+4*i)[0]-0x400000 in c)
            if ok>=max(3,int(n*0.7)):res.append((ok,sva+k+4*idx))
    res.sort(reverse=True)
    print(x,'run',hex(s+0x400000),'n',n,'idx',idx,[(o,hex(r+0x400000)) for o,r in res[:3]])
