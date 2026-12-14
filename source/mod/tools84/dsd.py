import sys,re
src=open('propagate.py').read().split("m=json.load")[0]
exec(src)
def big(pe,r,n):
    o=pe.off(r);return list(md.disasm(pe.d[o:o+n],pe.base+r))
r78=int(sys.argv[1],16);r84=int(sys.argv[2],16);n=int(sys.argv[3]) if len(sys.argv)>3 else 1800
A=big(a,r78,n);B=big(b,r84,n)
pat=re.compile(r'\[(e[a-z]{2}) \+ (0x[0-9a-f]+)\]')
same=diff=0;stop=None
for k,(x,y) in enumerate(zip(A,B)):
    if x.mnemonic!=y.mnemonic: stop=(k,x,y);break
    ma=pat.findall(x.op_str);mb=pat.findall(y.op_str)
    if [m for m in ma if m[0]!='esp']!=[m for m in mb if m[0]!='esp']:
        print(f"{x.address:x} {x.mnemonic} {x.op_str:36s} | {y.address:x} {y.op_str}");diff+=1
    elif ma: same+=1
    if x.mnemonic=='ret':break
print('compared',k+1,'insns; same-disp',same,'diff',diff,'stop' ,'ret/none' if not stop else (hex(stop[1].address),stop[1].mnemonic,stop[1].op_str,'|',stop[2].mnemonic,stop[2].op_str))
