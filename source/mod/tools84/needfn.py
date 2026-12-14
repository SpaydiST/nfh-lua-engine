import re,glob,os,collections
from vtdiff import *
base='..'
files=[base+'/pet-alarm/PetAlarmFix.cpp',base+'/second-neighbor/SecondNeighbor.cpp']+[f for f in glob.glob(base+'/pet-alarm/*.h')+glob.glob(base+'/second-neighbor/*.h') if 'Stock' not in f and not os.path.basename(f).startswith('test_')]
cons=set()
for f in files:
    for m in re.finditer(r'\b0x([0-9a-fA-F]{6})\b',open(f,encoding='utf8',errors='ignore').read()):
        v=int(m.group(1),16)
        if 0x401000<=v<0x4c0000: cons.add(v)
out=collections.defaultdict(list)
for v in sorted(cons):
    r=v-0x400000
    if r not in F: continue
    A=insns(a,st78,r);B=insns(b,st84,r and F[r])
    sh=collections.Counter();n=0
    for p,q in zip(A,B):
        if p.mnemonic!=q.mnemonic: break
        n+=1
        ma=[m for m in pat.findall(p.op_str) if m[0]!='esp'];mb=[m for m in pat.findall(q.op_str) if m[0]!='esp']
        for (r1,d1),(r2,d2) in zip(ma,mb):
            if d1!=d2: sh[(r1,d1,d2)]+=1
    print(hex(v),'->',hex(F[r]+0x400000),'insns',n,'SHIFT',dict(sh) if sh else '-')
