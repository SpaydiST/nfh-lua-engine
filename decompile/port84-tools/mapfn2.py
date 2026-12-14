import pefile,capstone,struct,os,sys
from capstone.x86 import *
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
AN='C:/Users/belig/.codex/.chatgpt-projects/g-p-6ac9742d1ec0819199412d5d3e21c612/analysis/'
class Img:
    def __init__(s,data,base,size,text):
        s.d=bytes(data);s.base=base;s.size=size;s.text=text
def loadpe(p,text=None):
    pe=pefile.PE(p); img=pe.get_memory_mapped_image(); t=[x for x in pe.sections if x.Name.startswith(b'.text')][0]
    return Img(img,pe.OPTIONAL_HEADER.ImageBase,pe.OPTIONAL_HEADER.SizeOfImage,(t.VirtualAddress,t.VirtualAddress+t.Misc_VirtualSize))
def load78():
    pe=pefile.PE('../bin/game.exe'); size=pe.OPTIONAL_HEADER.SizeOfImage; img=bytearray(size)
    for rva in [0x1000,0xe4000,0x106000,0x128000,0x15b000,0x1df000,0x1e6000,0x203000,0x223000,0x233000,0x243000,0x343000]:
        f=AN+'runtime-%x.bin'%rva
        if os.path.exists(f):
            d=open(f,'rb').read(); img[rva:rva+len(d)]=d
    return Img(img,0x400000,size,(0x1000,0xe4000))
def pattern(I,rva,n=60,maxb=500):
    pat=[];cnt=0
    for ins in md.disasm(I.d[rva:rva+maxb],I.base+rva):
        b=list(ins.bytes); mask=[False]*len(b)
        if ins.mnemonic in('call','jmp') and len(b)==5 and b[0] in(0xe8,0xe9):
            for k in range(1,5): mask[k]=True
        else:
            for off,sz in ((ins.disp_offset,ins.disp_size),(ins.imm_offset,ins.imm_size)):
                if sz==4 and off+4<=len(b):
                    v=struct.unpack_from('<I',bytes(b),off)[0]
                    if I.base<=v<I.base+I.size:
                        for k in range(4): mask[off+k]=True
        pat+=[None if m else x for x,m in zip(b,mask)]; cnt+=1
        if cnt>=n or (ins.mnemonic=='ret' and cnt>=8): break
    return pat
def search(I,pat,rng=None):
    lo,hi=rng or I.text; hits=[]
    first=[(i,x) for i,x in enumerate(pat) if x is not None]
    if not first: return hits
    i0,x0=first[0]; pos=lo
    while True:
        pos=I.d.find(bytes([x0]),pos,hi)
        if pos<0:break
        s=pos-i0
        if s>=lo and s+len(pat)<=len(I.d) and all(pat[k] is None or I.d[s+k]==pat[k] for k in range(len(pat))): hits.append(s)
        pos+=1
    return hits
def mapall(A,B,rvas,**kw):
    out={}
    for r in rvas:
        p=pattern(A,r,**kw); h=search(B,p); out[r]=h
    return out
if __name__=='__main__':
    which=sys.argv[1]
    if which=='gfx': A=loadpe('../bin/GFXEngine.dll');B=loadpe('../bin84/GFXEngine.dll')
    elif which=='exe': A=load78();B=loadpe('../bin84/game.exe')
    elif which=='loader': A=loadpe('../bin/Loader.dll');B=loadpe('../bin84/Loader.dll')
    for r,h in mapall(A,B,[int(x,16) for x in sys.argv[2:]]).items(): print(f"{r:06x} -> {[hex(x) for x in h[:4]]}")
