import struct,sys
B=r'C:\Users\belig\Documents\NFHTEST\bin84'
def load(p):
    d=open(p,'rb').read();pe=struct.unpack_from('<I',d,0x3c)[0]
    n=struct.unpack_from('<H',d,pe+6)[0];opt=struct.unpack_from('<H',d,pe+20)[0];sec=pe+24+opt
    base=struct.unpack_from('<I',d,pe+24+28)[0]
    return d,base,[struct.unpack_from('<8sIIII',d,sec+40*i) for i in range(n)]
def off(s,r):
    for nm,vs,va,rs,rp in s:
        if va<=r<va+max(vs,rs): return rp+r-va
    raise SystemExit("unmapped %x"%r)
g,gb,gs=load(B+r'\game.exe');x,xb,xs=load(B+r'\GFXEngine.dll');s,sb,ss=load(B+r'\SFXEngine.dll')
ok=True
def pro(img,base,secs,rva,h,pre=0,name=''):
    global ok
    o=off(secs,rva);b=img[o:o+8]
    good=b[0]==0x6a and b[1]==0xff and b[2]==0x68 and struct.unpack_from('<I',b,3)[0]==base+h
    if not good: ok=False
    print(name,hex(rva),'OK' if good else 'BAD '+b.hex())
for n,r,h in (('init',0x6970,0x9652a),('tick',0x8c50,0x96bda),('destroy',0x66c0,0x95411),('request',0xf1c0,0x971c8),('saveReq',0xf2c0,0x971a0),('savedCtor',0x63d0,0x96d4c),('endEvent',0x78270,0x93b78)):
    pro(g,gb,gs,r,h,name=n)
o=off(xs,0x2c240);print('draw',g[0:0] or x[o:o+16].hex(), 'expect handler',hex(xb+0x56f90))
for slot in (0xe79a8,0xe79cc):
    v=struct.unpack_from('<I',g,off(gs,slot))[0]; print('exit slot',hex(slot),hex(v-gb)); ok&=(v-gb==0x6900)
# SFX slots are filled at runtime? check relocation-free static vtable values
for nm,slot,fn in (('pause',0x143f4,0x39e0),('music',0x143b8,0x2c00),('fade',0x143bc,0x3080),('reset',0x143e4,0x35b0),('status',0x143c4,0x34c0),('volume',0x143dc,0x3530)):
    v=struct.unpack_from('<I',s,off(ss,slot))[0]; print('sfx',nm,hex(v-sb),'OK' if v-sb==fn else 'BAD'); ok&=(v-sb==fn)
print('ALL OK' if ok else 'FAIL')
