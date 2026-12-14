from pemap import *
import struct
L78="C:/Users/belig/Documents/NFHTEST/bin/Loader.dll";L84="C:/Users/belig/Documents/NFHTEST/bin84/Loader.dll"
a=PE(L78);b=PE(L84)
print('parse',[(l,hex(v)) for l,v in best(L78,L84,0x9c70)[1]])
def seh(pe,rva):
    o=pe.off(rva);bb=pe.d[o:o+16];i=bb.find(b'\x6a\xff\x68');return struct.unpack_from('<I',bb,i+3)[0]-pe.base if i>=0 else None
print('seh78',hex(seh(a,0x9c70)))
# references to vtable 0x274e8 and string 0x3e178 in .text (as imm/disp)
def refs(pe,rva):
    va=pe.base+rva;nm,vs,tva,rs,rp=pe.text;code=pe.d[rp:rp+vs];out=[];k=0
    pat=struct.pack('<I',va)
    while True:
        k=code.find(pat,k)
        if k<0:break
        out.append(tva+k);k+=1
    return out
for nm,r in (('vtbl',0x274e8),('str',0x3e178)):
    print(nm,[hex(x) for x in refs(a,r)])
