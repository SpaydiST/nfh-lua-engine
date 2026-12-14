import re,glob,sys,json
from pemap import *
root='C:/Users/belig/.codex/.chatgpt-projects/g-p-6ac9742d1ec0819199412d5d3e21c612/mod/'
files=[f for f in glob.glob(root+'second-neighbor/*.cpp')+glob.glob(root+'second-neighbor/*.h')+glob.glob(root+'pet-alarm/*.cpp')+glob.glob(root+'pet-alarm/*.h')+glob.glob(root+'offset-fix/*.cpp')+[root+'wasd.cpp'] if 'Stock' not in f]
vas={}
for f in files:
    t=open(f,encoding='utf-8',errors='ignore').read()
    for m in re.finditer(r'0x(4[0-9a-f]{5})\b',t):
        vas.setdefault(int(m.group(1),16),set()).add(f.split('mod/')[1])
g78=PE("C:/Users/belig/Documents/NFHTEST/bin/game.exe")
lo,hi=g78.rva_range()
fn=[v for v in vas if lo<=v-0x400000<hi]
dat=[v for v in vas if not(lo<=v-0x400000<hi) and v>0x400000]
json.dump({'fn':sorted(fn),'data':sorted(dat),'where':{hex(k):sorted(v) for k,v in vas.items()}},open('inv.json','w'))
print('text range',hex(lo),hex(hi),'fn',len(fn),'data',len(dat))
