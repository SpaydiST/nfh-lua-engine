import re,json,difflib,sys
src=open('propagate.py').read().split("m=json.load")[0]
exec(src)
d=json.load(open('sw_tables.json'))
names=["peep","sofa","piano","bath","pig","laundry","hunter","fitness","pie","barbecue","DIY","art","mail","suntan","tut2","tut3"]
gate={"sofa":0x20,"piano":0x1c,"bath":0xc,"pig":0xc,"laundry":0x1c,"fitness":0x18,"barbecue":0x1c,"DIY":0xc,"art":0x14}
def norm(i):
    s=i.mnemonic+' '+re.sub(r'0x[0-9a-f]{3,}','X',i.op_str)
    s=re.sub(r'\+ 0x[0-9a-f]{1,2}\]','+D]',s)
    s=re.sub(r'\b(call|j[a-z]+|jmp) X','\1 X',s)
    return s
def seq(pe,x,n=400):
    o=pe.off(x-0x400000);out=[]
    for i in md.disasm(pe.d[o:o+n*8],x):
        out.append(i)
        if len(out)>=n:break
    return out
for nm in sys.argv[1:]:
    t78=d[nm]['78'];t84=d[nm]['84'];g=gate[nm]
    pairs=list(zip(t78,t84)) if len(t78)==len(t84) else [(x,t84[i if i<14 else i-1]) for i,x in enumerate(t78) if i!=14]
    seen=set()
    for x,y in pairs:
        if (x,y) in seen:continue
        seen.add((x,y))
        A=seq(a,x,60);B=seq(b,y,60)
        # find gate refs in A
        for k,i in enumerate(A):
            if re.search(r'\[(e..) \+ 0x%x\]'%g,i.op_str) and not i.op_str.startswith('dword ptr [esp'):
                print('==',nm,'78 site',hex(i.address))
                for j in A[max(0,k-3):k+6]: print('   78',hex(j.address),j.mnemonic,j.op_str)
                # corresponding 84: locate by aligning normalized streams
                sa=[norm(j) for j in A];sb=[norm(j) for j in B]
                sm=difflib.SequenceMatcher(None,sa,sb,autojunk=False)
                for tag,i1,i2,j1,j2 in sm.get_opcodes():
                    if i1<=k<i2 or (i1<=k+1<i2):
                        print('   diff',tag,'78',i1,i2,'84',j1,j2)
                        for j in B[max(0,j1-2):j2+4]: print('   84',hex(j.address),j.mnemonic,j.op_str)
                break
