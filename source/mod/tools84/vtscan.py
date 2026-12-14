import struct
from pemap import *
G78="C:/Users/belig/Documents/NFHTEST/bin/game.exe";G84="C:/Users/belig/Documents/NFHTEST/bin84/game.exe"
def scan(path):
    pe=PE(path);lo,hi=pe.rva_range();res=[]
    for nm,vs,va,rs,rp in pe.secs:
        if nm.startswith(b'.text') or not rs: continue
        d=pe.d[rp:rp+rs];k=0;n=rs//4
        words=[struct.unpack_from('<I',d,4*i)[0] for i in range(n)]
        def istext(w): return lo<=w-pe.base<hi
        i=0
        while i<n:
            if istext(words[i]) and (i==0 or not istext(words[i-1])):
                j=i
                while j<n and istext(words[j]): j+=1
                res.append((va+4*i,j-i))
                i=j
            else:i+=1
    return pe,res
p78,t78=scan(G78);p84,t84=scan(G84)
print(len(t78),len(t84))
import json
json.dump({'t78':t78,'t84':t84},open('vt_tables.json','w'))
# level tables in 78 region
lv=[0x4e72d8,0x4e7870,0x4e7d5c,0x4e80f4,0x4e8404,0x4e87cc,0x4e8b94,0x4e8e40,0x4e916c,0x4e93d8,0x4e9868,0x4e9d48,0x4ea0cc,0x4ea414,0x4ea62c,0x4ea800]
d78={r:n for r,n in t78}
for v in lv: print(hex(v),d78.get(v-0x400000))
