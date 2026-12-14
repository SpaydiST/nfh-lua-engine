import struct,bisect,sys
from pemap import *
from capstone import *
B='C:/Users/belig/Documents/NFHTEST/'
md=Cs(CS_ARCH_X86,CS_MODE_32)
def run(name,vt78):
    p78=B+'bin/'+name;p84=B+'bin84/'+name
    a=PE(p78);b=PE(p84);st=sorted(starts(p78));st84=sorted(starts(p84))
    nm,vs,tva,rs,rp=a.text;code=a.d[rp:rp+vs];pat=struct.pack('<I',a.base+vt78);k=0;refs=[]
    while True:
        k=code.find(pat,k)
        if k<0:break
        refs.append(tva+k);k+=1
    print(name,hex(vt78),'refs',[hex(r) for r in refs])
    for r in refs:
        f=st[bisect.bisect_right(st,r)-1]
        res=bestS(p78,p84,f)
        print(' ref',hex(r),'func',hex(f),[(l,hex(v)) for l,v in res[1]])
        for l,v in res[1][:1]:
            o=b.off(v);ins=list(md.disasm(b.d[o:o+0x200],b.base+v))
            imm=[(hex(i.address-b.base),i.op_str) for i in ins if i.mnemonic=='mov' and 'dword ptr [' in i.op_str and i.op_str.endswith(tuple('0123456789abcdef')) and int(i.op_str.split(', ')[-1],16 if i.op_str.split(', ')[-1].startswith('0x') else 10)>=b.base+0x10000 and ']' in i.op_str.split(', ')[0]][:6] if False else None
            for i in ins:
                if i.mnemonic=='mov' and i.op_str.startswith('dword ptr [e') and i.op_str.split(', ')[-1].startswith('0x') :
                    val=int(i.op_str.split(', ')[-1],16)
                    if b.base+0x1000<=val<b.base+0xb0000 and '+' not in i.op_str.split(', ')[0].replace('dword ptr [','')[:3]: print('   cand',hex(i.address-b.base),i.op_str)
                if i.mnemonic=='ret':break
run(sys.argv[1],int(sys.argv[2],16))
