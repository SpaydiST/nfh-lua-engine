import json,bisect,collections,struct
from pemap import *
G78="C:/Users/belig/Documents/NFHTEST/bin/game.exe";G84="C:/Users/belig/Documents/NFHTEST/bin84/game.exe"
a=PE(G78);b=PE(G84)
st78=sorted(starts(G78));st84=sorted(starts(G84))
def extent(pe,sts,r):
    k=bisect.bisect_right(sts,r)
    return (sts[k] if k<len(sts) else pe.rva_range()[1])-r
def insns(pe,sts,r):
    o=pe.off(r);n=min(extent(pe,sts,r),0x2000)
    return list(md.disasm(pe.d[o:o+n],pe.base+r))
m=json.load(open('map_game.json'))
M={}
for k,v in m.items():
    h=v.get('hits',[])
    if h and h[0][0]>=min(v['len'],40) and (len(h)==1 or h[0][0]>h[1][0]+3): M[int(k,16)-0x400000]=int(h[0][1],16)
# add confirmed
M.update({0x33fc0:0x49f80,0x1be70:0x3ab40,0x29310:0x3ea50,0x2d4a0:0x42f50,0x2d2b0:0x42d60,0x33030:0x48bf0,0x2ec10:0x44670,0x70530:0x792c0})
lo,hi=a.rva_range()
def isfn(r): return lo<=r<hi
conf=collections.defaultdict(collections.Counter)
dat=collections.defaultdict(collections.Counter)
done=set()
def calls_and_refs(pe,ins):
    cs=[];ds=[]
    for i in ins:
        if i.mnemonic=='call' and i.op_str.startswith('0x') :
            cs.append(int(i.op_str,16)-pe.base)
        import re
        for mm in re.findall(r'0x[0-9a-f]{6,8}',i.op_str):
            v=int(mm,16)
            if v>=pe.base and i.mnemonic not in('call','jmp') and not i.mnemonic.startswith('j'): ds.append(v-pe.base)
    return cs,ds
changed=True;rounds=0
while changed and rounds<12:
    changed=False;rounds+=1
    for r78,r84 in list(M.items()):
        if (r78,r84) in done: continue
        done.add((r78,r84))
        try:
            A=insns(a,st78,r78);B=insns(b,st84,r84)
        except Exception: continue
        ca,da=calls_and_refs(a,A);cb,db=calls_and_refs(b,B)
        if len(ca)==len(cb):
            for x,y in zip(ca,cb):
                if isfn(x): conf[x][y]+=1
        if len(da)==len(db):
            for x,y in zip(da,db): dat[x][y]+=1
    for x,c in conf.items():
        if x in M: continue
        y,n=c.most_common(1)[0]
        tot=sum(c.values())
        if n>=1 and n==tot or (n>=2 and n>tot*0.7):
            M[x]=y;changed=True
    print('round',rounds,'mapped',len(M),flush=True)
json.dump({hex(k):hex(v) for k,v in M.items()},open('map_full.json','w'))
dd={}
for x,c in dat.items():
    y,n=c.most_common(1)[0];dd[hex(x)]=(hex(y),n,sum(c.values()))
json.dump(dd,open('map_data.json','w'))
print('data pairs',len(dd))
