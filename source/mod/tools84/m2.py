import sys
from pemap import *
a,b=sys.argv[1],sys.argv[2]
for x in sys.argv[3:]:
    r=int(x,16);n,res=best(a,b,r)
    print(hex(r),'len',n,[(l,hex(v)) for l,v in res])
