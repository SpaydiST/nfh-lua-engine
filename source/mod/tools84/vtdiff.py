import sys,struct,json,re,collections
src=open('propagate.py').read().split("m=json.load")[0]
exec(src)
F={int(k,16):int(v,16) for k,v in json.load(open('map_full3.json')).items()}
def u(pe,r): return struct.unpack_from('<I',pe.d,pe.off(r))[0]
pat=re.compile(r'\[(e[a-z]{2}) \+ (0x[0-9a-f]+)\]')
def pairs(v78,v84,n,shift_at=None):
    out=[]
    for i in range(n):
        x=u(a,v78+4*i)-0x400000
        j=i+(1 if shift_at is not None and i>=shift_at else 0)
        y=u(b,v84+4*j)-0x400000
        out.append((i,x,y))
    return out
def diffs(x,y):
    A=insns(a,st78,x);B=insns(b,st84,y);res=collections.Counter();stop=None
    for p,q in zip(A,B):
        if p.mnemonic!=q.mnemonic: stop=p.address;break
        ma=[m for m in pat.findall(p.op_str) if m[0] not in('esp',)];mb=[m for m in pat.findall(q.op_str) if m[0] not in('esp',)]
        for (r1,d1),(r2,d2) in zip(ma,mb):
            if r1==r2: res[(r1,int(d1,16),int(d2,16))]+=1
    return res
if __name__=='__main__':
    v78=int(sys.argv[1],16)-0x400000;v84=int(sys.argv[2],16)-0x400000;n=int(sys.argv[3]);sh=int(sys.argv[4]) if len(sys.argv)>4 else None
    tot=collections.defaultdict(collections.Counter)
    for i,x,y in pairs(v78,v84,n,sh):
        try:r=diffs(x,y)
        except Exception as e: continue
        for (reg,d1,d2),c in r.items(): tot[reg][(d1,d2)]+=c
    for reg in ('ecx','esi','edi','ebp','ebx','eax','edx'):
        sh_=sorted((d1,d2,c) for (d1,d2),c in tot[reg].items() if d1!=d2)
        same=sorted(set(d1 for (d1,d2) in tot[reg] if d1==d2))
        print(reg,'SHIFT',[(hex(a_),hex(b_),c) for a_,b_,c in sh_],'| same',[hex(x) for x in same][:40])
