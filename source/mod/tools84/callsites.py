import bisect,json
from vtdiff import *
G78="C:/Users/belig/Documents/NFHTEST/bin/game.exe";G84="C:/Users/belig/Documents/NFHTEST/bin84/game.exe"
def padstarts(pe):
    lo,hi=pe.rva_range();o=pe.off(lo);code=pe.d[o:o+hi-lo];c=[]
    for k in range(1,len(code)):
        if code[k-1] in (0xcc,0x90,0xc3,0xc2) and code[k] not in (0xcc,0x90): c.append(lo+k)
    return c
P78=padstarts(a)
sites=[0x417ee2,0x42b6a0,0x43bb70,0x43bcb5,0x43ecb4,0x4414f4,0x445ed7,0x446223,0x443445,0x46ffb4,0x45cfd5,0x46f906]
out={}
for v in sites:
    r=v-0x400000;i=bisect.bisect_right(P78,r)-1;found=None
    for j in range(i,max(0,i-12),-1):
        fs=P78[j]
        if r-fs>0x900: break
        try:n,res=bestS(G78,G84,fs,n=30)
        except Exception: continue
        if res and res[0][0]>=min(n,20):
            # align instructions
            A=insns(a,st78,fs) if False else list(md.disasm(a.d[a.off(fs):a.off(fs)+0x900],0x400000+fs))
            B=list(md.disasm(b.d[b.off(res[0][1]):b.off(res[0][1])+0x900],0x400000+res[0][1]))
            for p,q in zip(A,B):
                if p.mnemonic!=q.mnemonic: break
                if p.address==v: found=(fs+0x400000,res[0][1]+0x400000,q.address,[(s,hex(x+0x400000)) for s,x in res[:3]]);break
            if found: break
    print(hex(v),'->',(hex(found[2]),'fn',hex(found[0]),'->',hex(found[1]),found[3]) if found else None)
    if found: out[hex(v)]=hex(found[2])
json.dump(out,open('callsites84.json','w'))
