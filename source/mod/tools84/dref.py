import json,re,sys
from pemap import *
from capstone import *
B='C:/Users/belig/Documents/NFHTEST/'
md=Cs(CS_ARCH_X86,CS_MODE_32)
f=json.load(open('map_full3.json'))
a=PE(B+'bin/game.exe');b=PE(B+'bin84/game.exe')
import bisect
st78=sorted(starts(B+'bin/game.exe'));st84=sorted(starts(B+'bin84/game.exe'))
def refs(pe,sts,r,limit=0x1800):
    k=bisect.bisect_right(sts,r);end=sts[k] if k<len(sts) else r+limit
    o=pe.off(r);out=[]
    for i in md.disasm(pe.d[o:o+min(end-r,limit)],pe.base+r):
        for m in re.findall(r'0x[0-9a-f]{6}',i.op_str):
            v=int(m,16)
            if v>=pe.base+0xe0000 and not i.mnemonic.startswith('j') and i.mnemonic!='call': out.append((hex(i.address),i.mnemonic,hex(v)))
    return out
r78=int(sys.argv[1],16)-0x400000
r84=int(f[hex(r78)],16)
A=refs(a,st78,r78);Bz=refs(b,st84,r84)
print(len(A),len(Bz))
for x,y in zip(A,Bz): print(x,y)
