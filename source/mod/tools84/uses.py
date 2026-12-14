import re,glob,collections,os
files=['pet-alarm/PetAlarmFix.cpp','second-neighbor/SecondNeighbor.cpp']+[f for f in glob.glob('pet-alarm/*.h')+glob.glob('second-neighbor/*.h') if 'Stock' not in f and not os.path.basename(f).startswith('test_')]
c=collections.defaultdict(collections.Counter)
for f in files:
    s=open(f,encoding='utf8',errors='ignore').read()
    for m in re.finditer(r'(?:field|method)<[^;()]*?>\(\s*([A-Za-z_][\w.>\-]*(?:\([^()]*\))?)\s*,\s*(0x[0-9a-f]+)',s):
        c[m.group(1)][m.group(2)]+=1
for k,v in sorted(c.items(),key=lambda kv:-sum(kv[1].values())): print(k,dict(sorted(v.items())))
