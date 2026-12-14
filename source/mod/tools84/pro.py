import sys
sys.path.insert(0,'.')
from pemap import PE
g=PE('C:/Users/belig/Documents/NFHTEST/bin84/game.exe')
for rva,seh in [(0x39cd0,0x8bfd8),(0x39600,0x8bf9b),(0x7a690,0x943e8),(0x72390,0x929e8),(0x48180,0x8d898)]:
    o=g.off(rva);b=g.d[o:o+12]
    print(hex(rva),b.hex(),'expect handler',hex(0x400000+seh))
l=PE('C:/Users/belig/Documents/NFHTEST/bin84/Loader.dll')
o=l.off(0x5680);print('loader',l.d[o:o+14].hex(),'base',hex(l.base),'seh rva',hex(0x1a49f))
