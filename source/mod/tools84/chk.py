import re,sys,glob
t=open('GameBuild.h').read()
have=set(int(x,16) for x in re.findall(r'\{0x([0-9a-f]+),0x[0-9a-f]+\}',t))
for f in sys.argv[1:]:
    s=open(f,encoding='utf8',errors='ignore').read()
    miss=sorted(set(int(x,16) for x in re.findall(r'\b0x([45][0-9a-f]{5})\b',s))-have)
    print(f,[hex(m) for m in miss])
