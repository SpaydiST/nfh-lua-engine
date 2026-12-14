import struct
from pemap import *
G78="C:/Users/belig/Documents/NFHTEST/bin/game.exe";G84="C:/Users/belig/Documents/NFHTEST/bin84/game.exe"
X78="C:/Users/belig/Documents/NFHTEST/bin/GFXEngine.dll";X84="C:/Users/belig/Documents/NFHTEST/bin84/GFXEngine.dll"
a=PE(G78);b=PE(G84);ga=PE(X78);gb=PE(X84)
ok=True
def chk(name,c):
    global ok
    print(('OK  ' if c else 'FAIL'),name); ok&=bool(c)
for n,(pa,pb,ra,rb) in {'key':(a,b,0x7500,0x8340),'update':(a,b,0x7d20,0x8c50),'message ctor':(a,b,0x88b0,0x97e0),
   'level room lookup':(a,b,0x331b0,0x48d70),'copy ref':(a,b,0x615d0,0x5f670),'string ctor':(a,b,0x12db0,0x13f70),
   'gfx room':(ga,gb,0x2b650,0x2baf0),'gfx actor':(ga,gb,0x2b4e0,0x2b980)}.items():
    n40=min(60,40)
    l=lcp(seqS(pa,ra,40),seqS(pb,rb,40)); chk(f'{n} prologue match {l}/40',l>=(14 if 'ref' in n or 'lookup' in n else 20))
def u(pe,r): return struct.unpack_from('<I',pe.d,pe.off(r))[0]
chk('slot key 84',u(b,0xe79b0)==0x408340); chk('slot update 84',u(b,0xe79b8)==0x408c50)
chk('slot key 78',u(a,0xefb88)==0x407500); chk('slot update 78',u(a,0xefb90)==0x407d20)
print('ALL OK' if ok else 'FAILED')
