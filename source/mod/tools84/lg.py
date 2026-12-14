from pemap import *
import struct
B='C:/Users/belig/Documents/NFHTEST/'
def seh(pe,rva):
    o=pe.off(rva);bb=pe.d[o:o+20];i=bb.find(b'\x6a\xff\x68');return struct.unpack_from('<I',bb,i+3)[0]-pe.base if i>=0 else None
for name,rvas in (('Loader.dll',[0x40b0,0x5580]),('GFXEngine.dll',[0x29460])):
    a=PE(B+'bin/'+name);b=PE(B+'bin84/'+name)
    for r in rvas:
        res=bestS(B+'bin/'+name,B+'bin84/'+name,r)
        print(name,hex(r),'seh78',hex(seh(a,r) or 0),[ (l,hex(v),hex(seh(b,v) or 0)) for l,v in res[1]] if isinstance(res,tuple) else res)
