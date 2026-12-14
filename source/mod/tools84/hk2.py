import json,struct
from pemap import *
B='C:/Users/belig/Documents/NFHTEST/'
f=json.load(open('map_full3.json'))
g=PE(B+'bin84/game.exe')
def info(r78):
    r=f.get(hex(r78))
    if not r: return None
    r=int(r,16);o=g.off(r);bb=g.d[o:o+16]
    i=bb.find(b'\x6a\xff\x68')
    h=struct.unpack_from('<I',bb,i+3)[0] if i>=0 else None
    return hex(r),bb[:i].hex() if i>=0 else bb.hex(),hex(h) if h else None
for r in [0x1b310,0x2f2d0,0x2f250,0x31cc0,0x32320,0x33030,0x6aa40,0x6e540,0x6acf0,0x70530,0x72120,0x72430]:
    print(hex(r),info(r))
for name,rva in (('Loader.dll',0x41b0),('GFXEngine.dll',0x29a60)):
    p=PE(B+'bin84/'+name);o=p.off(rva);print(name,hex(rva),p.d[o:o+14].hex())
