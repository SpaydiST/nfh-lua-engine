import sys,re
src=open('propagate.py').read().split("m=json.load")[0]
exec(src)
def big(pe,r,n):
    o=pe.off(r);return list(md.disasm(pe.d[o:o+n],pe.base+r))
r78=int(sys.argv[1],16);r84=int(sys.argv[2],16);n=int(sys.argv[3]) if len(sys.argv)>3 else 400
A=big(a,r78,n);B=big(b,r84,n)
pat=re.compile(r'\[(e[a-z]{2})(?: \+ (0x[0-9a-f]+))?\]')
for x,y in zip(A,B):
    if x.mnemonic=='ret' and y.mnemonic=='ret': print('ret');break
    if pat.search(x.op_str) or x.mnemonic=='call':
        print(f"{x.address:x} {x.mnemonic} {x.op_str:40s} | {y.address:x} {y.mnemonic} {y.op_str}")
