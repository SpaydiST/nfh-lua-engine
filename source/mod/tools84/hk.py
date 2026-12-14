p='pet-alarm/PetAlarmFix.cpp';s=open(p,encoding='utf8').read()
a=s.index('    investigateHooks[0]={base+0x1b000');b=s.index('    if(!investigateHookSet.prepare')
new=open('tools84/hk.txt',encoding='utf8').read()
s=s[:a]+new+s[b:]
open(p,'w',encoding='utf8').write(s)
