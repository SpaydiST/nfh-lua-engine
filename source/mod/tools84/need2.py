import re,json,sys,glob
t=open('GameBuild.h').read()
have=set(int(x,16) for x in re.findall(r'\{0x([0-9a-f]+),0x[0-9a-f]+\}',t))
f=json.load(open('tools84/map_full3.json'));d=json.load(open('tools84/map_data3.json'))
files=sys.argv[1:]
miss={}
for fn in files:
    s=open(fn,encoding='utf8',errors='ignore').read()
    for x in re.findall(r'\b0x([45][0-9a-f]{5})\b',s):
        v=int(x,16)
        if v not in have and v!=0x400000: miss.setdefault(v,set()).add(fn.split('/')[-1])
res={}
for v in sorted(miss):
    r=hex(v-0x400000);fm=f.get(r)
    dm=None
    # data: find run containing
    for k,(b,n,tot) in d.items():
        k0=int(k,16)
        if k0<=v-0x400000<k0+n*0+4096 and False: pass
    print(hex(v),'func->',fm,'|',sorted(miss[v]))
