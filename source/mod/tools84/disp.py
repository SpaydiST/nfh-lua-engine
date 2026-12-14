import json,re,collections
src=open('propagate.py').read().split("m=json.load")[0]
exec(src)
F={int(k,16):int(v,16) for k,v in json.load(open('map_full3.json')).items()}
pat=re.compile(r'\[(e[a-z]{2})(?: \+ (0x[0-9a-f]+))?\]')
def strip(i):
    s=i.mnemonic+' '+i.op_str
    s=re.sub(r'0x[0-9a-f]{5,8}','A',s)   # addresses
    return pat.sub(lambda m:'['+m.group(1)+'+D]' if m.group(2) else '['+m.group(1)+']',s)
cnt=collections.defaultdict(collections.Counter)  # (reg)->(d78,d84)
perfn=collections.defaultdict(list)
for r78,r84 in F.items():
    try:A=insns(a,st78,r78);B=insns(b,st84,r84)
    except Exception: continue
    n=min(len(A),len(B))
    for x,y in zip(A[:n],B[:n]):
        sx,sy=strip(x),strip(y)
        if sx!=sy: break   # stop at first divergence (keeps alignment safe)
        mx=pat.findall(x.op_str);my=pat.findall(y.op_str)
        for (rx,dx),(ry,dy) in zip(mx,my):
            if dx or dy:
                cnt[rx][(int(dx,16) if dx else 0,int(dy,16) if dy else 0)]+=1
json.dump({k:{f"{a_:x}:{b_:x}":c for (a_,b_),c in v.items()} for k,v in cnt.items()},open('disp.json','w'))
for reg,c in cnt.items():
    d=collections.Counter()
    for (x,y),n in c.items(): d[y-x]+=n
    print(reg,dict(d.most_common(8)))
