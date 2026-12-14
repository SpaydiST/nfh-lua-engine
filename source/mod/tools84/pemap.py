import struct,re,capstone,sys,functools
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
class PE:
    def __init__(s,p):
        s.d=open(p,'rb').read();d=s.d
        pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];opt=struct.unpack_from('<H',d,pe+20)[0]
        s.base=struct.unpack_from('<I',d,pe+24+28)[0];sec=pe+24+opt
        s.secs=[struct.unpack_from('<8sIIII',d,sec+40*i) for i in range(n)]
        s.text=[x for x in s.secs if x[0].startswith(b'.text')][0]
    def off(s,r):
        for nm,vs,va,rs,rp in s.secs:
            if va<=r<va+max(vs,rs): return rp+r-va
    def u32(s,r): return struct.unpack_from('<I',s.d,s.off(r))[0]
    def rva_range(s):
        nm,vs,va,rs,rp=s.text;return va,va+vs
def norm(i,base):
    t=i.op_str
    def f(m):
        v=int(m.group(0),16)
        return '#' if v>=base else m.group(0)
    t=re.sub(r'0x[0-9a-f]+',f,t)
    if i.mnemonic in('call','jmp') and re.fullmatch(r'0x[0-9a-f]+',i.op_str): t='#'
    if i.mnemonic.startswith('j') and re.fullmatch(r'0x[0-9a-f]+',i.op_str): t='J'
    return i.mnemonic+' '+t
def seq(pe,rva,n=14):
    o=pe.off(rva);out=[]
    for i in md.disasm(pe.d[o:o+n*8],pe.base+rva):
        out.append(norm(i,pe.base))
        if len(out)>=n:break
    return out
@functools.lru_cache(None)
def starts(path):
    pe=PE(path);lo,hi=pe.rva_range();o=pe.off(lo);code=pe.d[o:o+hi-lo]
    res=[];i=0
    prev_pad=True
    for k in range(len(code)):
        pass
    # candidate function starts: after >=1 int3/nop padding or after ret
    c=[]
    for k in range(1,len(code)):
        if code[k-1] in(0xcc,0x90,0xc3) or (k>=3 and code[k-3]==0xc2): 
            if code[k] not in(0xcc,0x90): c.append(lo+k)
    return c
def find(a,b,rva,n=10):
    A=PE(a);B=PE(b);sa=seq(A,rva,n);hits=[]
    for r in starts(b):
        sb=seq(B,r,n)
        if sb==sa: hits.append(r)
    return hits
if __name__=='__main__':
    a,b=sys.argv[1],sys.argv[2]
    for x in sys.argv[3:]:
        r=int(x,16);h=find(a,b,r)
        print(hex(r),'->',[hex(v) for v in h])

def lcp(x,y):
    n=0
    for p,q in zip(x,y):
        if p!=q:break
        n+=1
    return n
def best(a,b,rva,n=120,top=3):
    A=PE(a);B=PE(b);sa=seq(A,rva,n);res=[]
    for r in starts(b):
        sb=seq(B,r,n);l=lcp(sa,sb)
        if l>=6: res.append((l,r))
    res.sort(reverse=True);return len(sa),res[:top]

_c4={}
def best(a,b,rva,n=120,top=3,pre=3):
    A=PE(a);B=PE(b);sa=seq(A,rva,n);res=[]
    if b not in _c4:
        _c4[b]={r:seq(B,r,pre) for r in starts(b)}
    for r,s4 in _c4[b].items():
        if s4==sa[:pre]:
            l=lcp(sa,seq(B,r,n))
            if l>=6: res.append((l,r))
    res.sort(reverse=True);return len(sa),res[:top]

import re as _re
LOOSE=False
_old_norm=norm
def norm(i,base):
    t=_old_norm(i,base)
    if LOOSE:
        t=_re.sub(r'\b(eax|ebx|ecx|edx|esi|edi|ebp|al|bl|cl|dl)\b','R',t)
        t=_re.sub(r'0x[0-9a-f]+','N',t) if False else t
    return t

# --- string-aware sequences ---
def _strat(pe,va):
    r=va-pe.base
    if r<0:return None
    o=pe.off(r)
    if o is None:return None
    s=pe.d[o:o+48]
    if len(s)>=4 and s[1]==0 and s[3]==0 and 0x20<=s[0]<0x7f and 0x20<=s[2]<0x7f:
        t=s.decode('utf-16le',errors='ignore').split('\0')[0]
        return 'W:'+t
    k=0
    while k<len(s) and 0x20<=s[k]<0x7f:k+=1
    if k>=3 and (k==len(s) or s[k]==0): return 'A:'+s[:k].decode()
    return None
def seqS(pe,rva,n=14):
    o=pe.off(rva);out=[]
    for i in md.disasm(pe.d[o:o+n*8],pe.base+rva):
        t=norm(i,pe.base)
        if '#' in t and i.mnemonic not in('call','jmp') :
            import re as _r
            for m in _r.findall(r'0x[0-9a-f]+',i.mnemonic+' '+i.op_str):
                v=int(m,16)
                if v>=pe.base:
                    s=_strat(pe,v)
                    if s: t=t+'|'+s
        out.append(t)
        if len(out)>=n:break
    return out
_c4s={}
def bestS(a,b,rva,n=120,top=3,pre=3):
    A=PE(a);B=PE(b);sa=seqS(A,rva,n);res=[]
    if b not in _c4s: _c4s[b]={r:seq(B,r,pre) for r in starts(b)}
    for r,s4 in _c4s[b].items():
        if s4==seq(A,rva,pre):
            l=lcp(sa,seqS(B,r,n))
            if l>=6: res.append((l,r))
    res.sort(reverse=True);return len(sa),res[:top]
