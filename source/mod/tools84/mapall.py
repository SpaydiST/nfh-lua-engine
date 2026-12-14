import json,sys
from pemap import *
G78="C:/Users/belig/Documents/NFHTEST/bin/game.exe";G84="C:/Users/belig/Documents/NFHTEST/bin84/game.exe"
inv=json.load(open('inv.json'));out={}
for v in inv['fn']:
    r=v-0x400000
    if r>=0x8e000: continue  # funclets handled via prologue
    try:
        n,res=best(G78,G84,r,n=120,top=2)
    except Exception as e:
        out[hex(v)]={'err':str(e)};continue
    out[hex(v)]={'len':n,'hits':[(l,hex(x)) for l,x in res]}
json.dump(out,open('map_game.json','w'))
print('done',len(out))
