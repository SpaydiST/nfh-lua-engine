import json,bisect,collections,re,struct
from pemap import *
G78="C:/Users/belig/Documents/NFHTEST/bin/game.exe";G84="C:/Users/belig/Documents/NFHTEST/bin84/game.exe"
a=PE(G78);b=PE(G84)
def padstarts(pe):
    lo,hi=pe.rva_range();o=pe.off(lo);code=pe.d[o:o+hi-lo];c=[]
    for k in range(1,len(code)):
        if code[k-1]==0xcc and code[k]!=0xcc: c.append(lo+k)
    return c
st78=padstarts(PE(G78));st84=padstarts(PE(G84))
lo,hi=a.rva_range()
def extent(pe,sts,r):
    k=bisect.bisect_right(sts,r);return (sts[k] if k<len(sts) else pe.rva_range()[1])-r
def insns(pe,sts,r):
    o=pe.off(r);n=min(extent(pe,sts,r),0x2000);return list(md.disasm(pe.d[o:o+n],pe.base+r))
M={int(k,16):int(v,16) for k,v in json.load(open('map_full2.json')).items()}
D={0:0}
# level tables: rigid delta
lv=[0x4e72d8,0x4e7870,0x4e7d5c,0x4e80f4,0x4e8404,0x4e87cc,0x4e8b94,0x4e8e40,0x4e916c,0x4e93d8,0x4e9868,0x4e9d48,0x4ea0cc,0x4ea414,0x4ea62c,0x4ea800]
DT={}
for v in lv:
    for i in range(-8,8):
        r=v-0x400000+4*i
        x=a.u32(r)-0x400000;y=b.u32(r-0x569c)-0x400000
        if lo<=x<hi and lo<=y<b.rva_range()[1]:
            M.setdefault(x,y)
            DT[hex(r)]=hex(r-0x569c)
def refs(pe,ins,lo_,hi_):
    out=[]
    for i in ins:
        if i.mnemonic in('call','jmp') or i.mnemonic.startswith('j'):continue
        for mm in re.findall(r'0x[0-9a-f]{6,8}',i.op_str):
            v=int(mm,16)-pe.base
            if lo_<=v<hi_: out.append(v)
    return out
lo4,hi4=b.rva_range()
done=set();rounds=0;changed=True
dat=collections.defaultdict(collections.Counter)
while changed and rounds<15:
    changed=False;rounds+=1
    conf=collections.defaultdict(collections.Counter)
    for r78,r84 in list(M.items()):
        try:A=insns(a,st78,r78);B=insns(b,st84,r84)
        except Exception:continue
        ca=[int(i.op_str,16)-a.base for i in A if i.mnemonic=='call' and i.op_str.startswith('0x')]
        cb=[int(i.op_str,16)-b.base for i in B if i.mnemonic=='call' and i.op_str.startswith('0x')]
        if len(ca)==len(cb):
            for x,y in zip(ca,cb):
                if lo<=x<hi: conf[x][y]+=1
        fa=refs(a,A,lo,hi);fb=refs(b,B,lo4,hi4)
        if len(fa)==len(fb):
            for x,y in zip(fa,fb): conf[x][y]+=1
        da=refs(a,A,hi,0x400000);db=refs(b,B,hi4,0x400000)
        if len(da)==len(db):
            for x,y in zip(da,db): dat[x][y]+=1
    for x,c in conf.items():
        if x in M:continue
        y,n=c.most_common(1)[0];tot=sum(c.values())
        if n==tot or (n>=2 and n>tot*0.7): M[x]=y;changed=True
    print('round',rounds,len(M),flush=True)
json.dump({hex(k):hex(v) for k,v in M.items()},open('map_full3.json','w'))
dd={hex(x):(hex(c.most_common(1)[0][0]),c.most_common(1)[0][1],sum(c.values())) for x,c in dat.items()}
json.dump(dd,open('map_data3.json','w'));print('data',len(dd))
