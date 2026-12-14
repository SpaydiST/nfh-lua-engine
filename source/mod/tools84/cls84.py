import re,struct,sys
src=open('propagate.py').read().split("m=json.load")[0]
exec(src)
gb=open('../GameBuild.h',encoding='utf8').read()
tbl={int(x,16):int(y,16) for x,y in re.findall(r'\{0x([0-9a-f]+),0x([0-9a-f]+)\}',gb)}
cls=[("peep",0x45b0a0),("sofa",0x459dc0),("piano",0x457ce0),("bath",0x456a90),("pig",0x455ca0),("laundry",0x441060),("hunter",0x452a50),("fitness",0x44f620),("pie",0x44cec0),("barbecue",0x44b9f0),("DIY",0x43e490),("art",0x4431e0),("mail",0x449820),("suntan",0x4487b0),("tut2",0x445590),("tut3",0x4444b0)]
def vtab(pe,va):
    o=pe.off(va-0x400000)
    for i in md.disasm(pe.d[o:o+0x80],va):
        m=re.search(r'dword ptr \[e.. *\], (0x[0-9a-f]+)$',i.op_str)
        if i.mnemonic=='mov' and m and 0x4c0000<int(m.group(1),16)<0x530000: return int(m.group(1),16)
def rd(pe,va,n):
    o=pe.off(va-0x400000);return [struct.unpack_from('<I',pe.d,o+4*i)[0] for i in range(n)]
def sw(pe,fva):
    o=pe.off(fva-0x400000);ins=list(md.disasm(pe.d[o:o+0x800],fva))
    for k,i in enumerate(ins):
        if i.mnemonic=='jmp' and '*4' in i.op_str:
            t=int(re.search(r'0x[0-9a-f]+\]',i.op_str).group(0)[:-1],16)
            c=[x for x in ins[:k] if x.mnemonic=='cmp' and re.match(r'e.., 0x[0-9a-f]+$',x.op_str)]
            if not c:
                print('  nocmp',[ (hex(x.address),x.mnemonic,x.op_str) for x in ins[max(0,k-6):k+1]]);return t,None
            return t,int(c[-1].op_str.split(',')[1],16)+1
res={}
for nm,f78 in cls:
    v78=vtab(a,f78);f84=tbl.get(f78);v84=vtab(b,f84) if f84 else None
    r={}
    for tag,pe,v in (('78',a,v78),('84',b,v84)):
        if not v: r[tag]=None;continue
        s2=rd(pe,v,3)[2];print(' ',nm,tag,hex(v),hex(s2));t,n=sw(pe,s2);r[tag]=(rd(pe,t,n) if n else [])
    print(nm,hex(f78),hex(f84) if f84 else None,len(r['78']) if r['78'] else None,len(r['84']) if r['84'] else None)
    res[nm]=r
import json
json.dump({k:{t:(v and [x for x in v]) for t,v in r.items()} for k,r in res.items()},open('sw_tables.json','w'))
