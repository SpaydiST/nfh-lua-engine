from pemap import *
import struct
G78="C:/Users/belig/Documents/NFHTEST/bin/game.exe";G84="C:/Users/belig/Documents/NFHTEST/bin84/game.exe"
L78="C:/Users/belig/Documents/NFHTEST/bin/Loader.dll";L84="C:/Users/belig/Documents/NFHTEST/bin84/Loader.dll"
g84=PE(G84);g78=PE(G78)
def seh(pe,rva):
    o=pe.off(rva);b=pe.d[o:o+16]
    # forms: 64a1 00000000 6aff 68 imm  OR 6aff 68 imm 64a1...
    i=b.find(b'\x6a\xff\x68')
    return struct.unpack_from('<I',b,i+3)[0]-pe.base if i>=0 else None
for n,r78,r84 in (('combine',0x33fc0,0x49f80),('place',0x1be70,0x3ab40),('xmlPlace',0x29310,0x3ea50),('factory',0x2d4a0,0x42f50),('destroy',0x2d2b0,0x42d60)):
    print(n,hex(r78),hex(seh(g78,r78) or 0),'->',hex(r84),hex(seh(g84,r84) or 0))
# slot holding 0x792c0
target=g84.base+0x792c0
for nm,vs,va,rs,rp in g84.secs:
    if nm.startswith(b'.text'):continue
    d=g84.d[rp:rp+rs]
    k=0
    while True:
        k=d.find(struct.pack('<I',target),k)
        if k<0:break
        print('slot at rva',hex(va+k));k+=1
print('78 slot value',hex(g78.u32(0xe726c+8)-g78.base))
# natives
for n,r in (('lookup',0x33030),('setpos',0x2ec10)):
    print(n,best(G78,G84,r)[1])
