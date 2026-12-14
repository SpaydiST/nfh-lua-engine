import pefile,struct,os
from mapfn import *
AN='C:/Users/belig/.codex/.chatgpt-projects/g-p-6ac9742d1ec0819199412d5d3e21c612/analysis/'
def load78():
    pe=pefile.PE('../bin/game.exe')
    size=pe.OPTIONAL_HEADER.SizeOfImage
    img=bytearray(size)
    for rva in [0x1000,0xe4000,0x106000,0x128000,0x15b000,0x1df000,0x1e6000,0x203000,0x223000,0x233000,0x243000,0x343000]:
        f=AN+'runtime-%x.bin'%rva
        if os.path.exists(f):
            d=open(f,'rb').read(); img[rva:rva+len(d)]=d
    rel=set()
    for b in pe.DIRECTORY_ENTRY_BASERELOC:
        for e in b.entries:
            if e.type==3: rel.add(e.rva)
    return img,0x400000,rel,(0x1000,0xe4000)
if __name__=='__main__':
    A=load78(); print(len(A[0]),len(A[2]))
    for ins in md.disasm(bytes(A[0][0x786c0:0x786c0+80]),0x786c0): print(hex(ins.address),ins.mnemonic,ins.op_str)
