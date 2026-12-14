import re,bisect
from pemap import *
from capstone import *
B='C:/Users/belig/Documents/NFHTEST/'
md=Cs(CS_ARCH_X86,CS_MODE_32)
p78=B+'bin/Loader.dll';p84=B+'bin84/Loader.dll'
a=PE(p78);b=PE(p84);st78=sorted(starts(p78));st84=sorted(starts(p84))
def calls(pe,sts,f,span=0x400):
    k=bisect.bisect_right(sts,f);end=sts[k] if k<len(sts) else f+span
    o=pe.off(f);out=[]
    for i in md.disasm(pe.d[o:o+min(end-f,span)],pe.base+f):
        m=re.match(r'dword ptr \[e[a-z]{2} \+ (0x[0-9a-f]+)\]$',i.op_str)
        if i.mnemonic=='call' and m: out.append(int(m.group(1),16))
    return out
nm,vs,tva,rs,rp=a.text
code=a.d[rp:rp+vs]
seen=set()
for want in (0x150,0x184):
    for ins in md.disasm(code,a.base+tva):
        pass
    break
# simple scan: functions containing call [reg+0x150] / [reg+0x184]
for f in st78:
    c=calls(a,st78,f)
    if 0x150 in c or 0x184 in c:
        res=bestS(p78,p84,f,n=60)
        v=res[1][0][1] if res[1] else None
        c84=calls(b,st84,v) if v else None
        print(hex(f),[hex(x) for x in c],'->',hex(v) if v else None,[hex(x) for x in c84] if c84 is not None else None,res[1][:1])
