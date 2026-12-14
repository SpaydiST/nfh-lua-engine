import re,json,collections
src=open('propagate.py').read().split("m=json.load")[0]
exec(src)
d=json.load(open('sw_tables.json'))
names=["peep","sofa","piano","bath","pig","laundry","hunter","fitness","pie","barbecue","DIY","art","mail","suntan","tut2","tut3"]
pat=re.compile(r'\[(e[a-z]{2}) \+ (0x[0-9a-f]+)\]')
def ins(pe,va,n=160):
    o=pe.off(va-0x400000);out=[]
    for i in md.disasm(pe.d[o:o+n*8],va):
        out.append(i)
        if len(out)>=n:break
    return out
res={}
for k,nm in enumerate(names):
    t78=d[nm]['78'];t84=d[nm]['84']
    if not t84 or not t78: continue
    pairs=[]
    if len(t78)==len(t84): pairs=list(zip(t78,t84))
    else:
        for i,x in enumerate(t78):
            if i==14: continue
            j=i if i<14 else i-1
            pairs.append((x,t84[j]))
    hist=collections.defaultdict(collections.Counter)
    seen=set()
    for x,y in pairs:
        if (x,y) in seen: continue
        seen.add((x,y))
        A=ins(a,x);B=ins(b,y)
        for p,q in zip(A,B):
            if p.mnemonic!=q.mnemonic: break
            ma=pat.findall(p.op_str);mb=pat.findall(q.op_str)
            if len(ma)==len(mb):
                for (r1,o1),(r2,o2) in zip(ma,mb):
                    if r1==r2 and r1!='esp' and r1!='ebp':
                        hist[(r1,int(o1,16))][int(o2,16)]+=1
    res[nm]=hist
    print(nm)
    for (r,o),c in sorted(hist.items(),key=lambda z:(z[0][0],z[0][1])):
        if o>=8 and o<=0x40:
            print('  ',r,hex(o),'->',dict((hex(a),b) for a,b in c.most_common(3)))
