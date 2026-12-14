import json,struct,sys
from pemap import *
B='C:/Users/belig/Documents/NFHTEST/'
a=PE(B+'bin/game.exe');b=PE(B+'bin84/game.exe')
f=json.load(open('map_full3.json'))
F={int(k,16):int(v,16) for k,v in f.items()}
vt=json.load(open('vt_tables.json'))
t84=vt['t84']
def slots(pe,rva,n):
    o=pe.off(rva);return [struct.unpack_from('<I',pe.d,o+4*i)[0]-pe.base for i in range(n)]
def pair(r78):
    n78=None
    for r,n in vt['t78']:
        if r==r78:n78=n
    if n78 is None: return 'not a known 78 vtable start'
    s78=slots(a,r78,n78);mapped=[F.get(x) for x in s78]
    best=[]
    for r,n in t84:
        s84=slots(b,r,n);score=sum(1 for m,x in zip(mapped,s84) if m is not None and m==x)
        best.append((score,r,n))
    best.sort(reverse=True)
    return n78,sum(1 for m in mapped if m),best[:3]
for x in sys.argv[1:]:
    print(x,pair(int(x,16)))
