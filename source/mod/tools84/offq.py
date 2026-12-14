import sys,json,re,collections
src=open('propagate.py').read().split("m=json.load")[0]
exec(src)
F={int(k,16):int(v,16) for k,v in json.load(open('map_full3.json')).items()}
pat=re.compile(r'\[(e[a-z]{2}) \+ (0x[0-9a-f]+)\]')
want=set(int(x,16) for x in sys.argv[1:])
hits=collections.defaultdict(list)
for r78,r84 in F.items():
    try:A=insns(a,st78,r78);B=insns(b,st84,r84)
    except Exception: continue
    for p,q in zip(A,B):
        if p.mnemonic!=q.mnemonic: break
        ma=[m for m in pat.findall(p.op_str) if m[0]!='esp'];mb=[m for m in pat.findall(q.op_str) if m[0]!='esp']
        for (r1,d1),(r2,d2) in zip(ma,mb):
            if int(d1,16) in want: hits[int(d1,16)].append((hex(r78+0x400000),r1,d1,d2))
for k in sorted(hits):
    cnt=collections.Counter((d1,d2) for _,_,d1,d2 in hits[k]);print(hex(k),dict(cnt))
    for h in hits[k][:6]:print('   ',h)
