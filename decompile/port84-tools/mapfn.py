import pefile,capstone,sys,re
def load(p):
    pe=pefile.PE(p); img=bytearray(pe.get_memory_mapped_image()); base=pe.OPTIONAL_HEADER.ImageBase
    rel=set()
    if hasattr(pe,'DIRECTORY_ENTRY_BASERELOC'):
        for b in pe.DIRECTORY_ENTRY_BASERELOC:
            for e in b.entries:
                if e.type==3: rel.add(e.rva)
    text=[s for s in pe.sections if s.Name.startswith(b'.text')][0]
    return img,base,rel,(text.VirtualAddress,text.VirtualAddress+text.Misc_VirtualSize)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
def pattern(img,rel,rva,n=48):
    """return list of byte-or-None for first n instrs of function, masking relocs and rel32 branch targets"""
    pat=[];cnt=0;off=rva
    for ins in md.disasm(bytes(img[rva:rva+400]),rva):
        b=list(ins.bytes)
        mask=[False]*len(b)
        for i in range(len(b)-3):
            if ins.address+i in rel:
                for k in range(4): mask[i+k]=True
        if ins.mnemonic in('call','jmp') and len(b)==5:
            for k in range(1,5): mask[k]=True
        # mask large immediates/disps of non-reloc? keep.
        pat+= [None if m else x for x,m in zip(b,mask)]
        cnt+=1
        if cnt>=n or ins.mnemonic=='ret': break
    return pat
def search(img,rng,pat):
    hits=[]
    L=len(pat); lo,hi=rng
    first=[(i,x) for i,x in enumerate(pat) if x is not None]
    i0,x0=first[0]
    data=bytes(img)
    pos=lo
    while True:
        pos=data.find(bytes([x0]),pos,hi)
        if pos<0:break
        s=pos-i0
        if s>=lo and all(pat[k] is None or data[s+k]==pat[k] for k in range(L)): hits.append(s)
        pos+=1
    return hits
if __name__=='__main__':
    a,b=sys.argv[1],sys.argv[2]
    A=load(a);B=load(b)
    for tok in sys.argv[3:]:
        rva=int(tok,16)
        pat=pattern(A[0],A[2],rva)
        hits=search(B[0],B[3],pat)
        print(f"{rva:06x}: pat{len(pat)}B -> {[hex(h) for h in hits[:5]]}")
