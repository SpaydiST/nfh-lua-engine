import re,glob,os,json,bisect,struct,collections
from vtdiff import *
base='..'
files=[base+'/pet-alarm/PetAlarmFix.cpp',base+'/second-neighbor/SecondNeighbor.cpp']+[f for f in glob.glob(base+'/pet-alarm/*.h')+glob.glob(base+'/second-neighbor/*.h') if 'Stock' not in f and not os.path.basename(f).startswith('test_')]
cons=collections.defaultdict(set)
for f in files:
    for m in re.finditer(r'\b0x([0-9a-fA-F]{6})\b',open(f,encoding='utf8',errors='ignore').read()):
        v=int(m.group(1),16)
        if 0x401000<=v<0x600000: cons[v].add(os.path.basename(f))
D={int(k,16):(int(v[0],16),v[1]) for k,v in json.load(open('map_data3.json')).items()}
FS=sorted(F)
manual={}
# schedule factories from aligned setup-function call lists
manual.update({0x45b0a0:0x4712d0,0x459dc0:0x470600,0x457ce0:0x46f100,0x456a90:0x46c490,0x455ca0:0x46b6e0,0x441060:0x456f30,0x452a50:0x4684c0,0x44f620:0x4651f0,0x44cec0:0x462bb0,0x44b9f0:0x461700,0x43e490:0x454460,0x4431e0:0x459060,0x449820:0x45f5d0,0x4487b0:0x45e5a0,0x445590:0x45b3c0,0x4444b0:0x45a2e0})
manual.update({0x45af40:0x470700,0x41b000:0x439cd0,0x41a8e0:0x439600,0x4e4758:0x4e07b8})
# PetAlarm tables rigid delta
for t in (0x4ea800,0x4e8b94,0x4ea62c,0x4e916c,0x4ea414,0x4ea0cc,0x4e9d48,0x4e7870,0x4e9868,0x4e93d8,0x4e8e40,0x4e72d8,0x4e7d5c,0x4e87cc,0x4e8404,0x4e80f4): manual[t]=t-0x569c
def func_of(r):
    i=bisect.bisect_right(FS,r)-1
    return FS[i] if i>=0 else None
def seh_of(pe,r,base_=0x400000):
    o=pe.off(r);d=pe.d[o:o+12]
    for k in range(0,8):
        if d[k]==0x68 and k>=2 and d[k-2]==0x6a: return struct.unpack_from('<I',d,k+1)[0]
    return None
seh78={}
for r in FS:
    s=seh_of(a,r)
    if s and 0x480000<=s<0x4b0000: seh78.setdefault(s,[]).append(r)
res={};unres=[]
for v in sorted(cons):
    r=v-0x400000
    if v in manual: res[v]=manual[v];continue
    if r in F: res[v]=F[r]+0x400000;continue
    if r in D: res[v]=D[r][0]+0x400000;continue
    hit=False
    for k,(t,n) in D.items():
        if k<=r<k+4*max(n,1): res[v]=t+(r-k)+0x400000;hit=True;break
    if hit: continue
    if v in seh78 and len(seh78[v])==1:
        fr=seh78[v][0];s84=seh_of(b,F[fr])
        if s84: res[v]=s84;continue
    # call-site: inside mapped function, align by instruction index
    fr=func_of(r)
    if fr is not None and r-fr<0x2000:
        A=insns(a,st78,fr);B=insns(b,st84,F[fr])
        for k,(p,q) in enumerate(zip(A,B)):
            if p.address==v and p.mnemonic==q.mnemonic: res[v]=q.address;hit=True;break
            if p.mnemonic!=q.mnemonic: break
    if hit: continue
    unres.append(v)
json.dump({hex(k):hex(v) for k,v in res.items()},open('addrmap84.json','w'),indent=0)
print('resolved',len(res),'unresolved',len(unres),[hex(x)+':'+','.join(sorted(cons[x])) for x in unres])
