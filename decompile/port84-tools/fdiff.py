import re,difflib,sys
from mapfn2 import *
def norm(I,rva,nbytes):
    out=[]
    for ins in md.disasm(I.d[rva:rva+nbytes],I.base+rva):
        s=ins.mnemonic+' '+re.sub(r'0x[0-9a-f]{5,}', 'ADDR', ins.op_str)
        if ins.mnemonic in('call','jmp','je','jne','jg','jl','jge','jle','ja','jb','jae','jbe','js','jns') and ins.op_str.startswith('0x'): s=ins.mnemonic+' T'
        out.append((ins.address-I.base,s))
    return out
def fdiff(A,ra,B,rb,n=1200,show=60):
    a=norm(A,ra,n);b=norm(B,rb,n)
    sm=difflib.SequenceMatcher(None,[x[1] for x in a],[x[1] for x in b],autojunk=False)
    c=0
    for tag,i1,i2,j1,j2 in sm.get_opcodes():
        if tag=='equal':continue
        c+=1
        if c>show:break
        print(tag,'78:',[(hex(a[k][0]),a[k][1]) for k in range(i1,min(i2,i1+4))],'| 84:',[(hex(b[k][0]),b[k][1]) for k in range(j1,min(j2,j1+4))])
    return a,b,sm
if __name__=='__main__':
    kind=sys.argv[1]
    A,B={'gfx':(loadpe('../bin/GFXEngine.dll'),loadpe('../bin84/GFXEngine.dll')),'exe':(load78(),loadpe('../bin84/game.exe'))}[kind]
    fdiff(A,int(sys.argv[2],16),B,int(sys.argv[3],16),int(sys.argv[4]) if len(sys.argv)>4 else 1200)
