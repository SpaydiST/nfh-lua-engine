#!/usr/bin/env python3
"""Compare reviewed VA labels with PE bytes and a hash-bound Ghidra export."""
import argparse
from collections import Counter
import csv
import hashlib
from pathlib import Path
import struct

def unpack(fmt, data, pos):
    if pos < 0 or len(data)-pos < struct.calcsize(fmt):
        raise ValueError(f'truncated structure at 0x{pos:x}')
    return struct.unpack_from(fmt,data,pos)

def read_pe(data):
    lfanew,=unpack('<I',data,0x3c)
    if data[:2] != b'MZ' or data[lfanew:lfanew+4] != b'PE\x00\x00':
        raise ValueError('not PE')
    machine,count,timestamp,_,_,optional_size,_=unpack('<HHIIIHH',data,lfanew+4)
    if machine!=0x014c or not 1<=count<=96 or optional_size<96:
        raise ValueError('expected PE32 i386')
    opt=lfanew+24
    magic,=unpack('<H',data,opt)
    if magic!=0x10b: raise ValueError('wrong optional header')
    base,=unpack('<I',data,opt+28)
    if base!=0x400000: raise ValueError(f'unexpected image base {base:#x}')
    sections=[]
    for i in range(count):
        off=opt+optional_size+i*40
        name=data[off:off+8].split(b'\0',1)[0].decode('ascii','replace')
        size,rva,raw_size,raw_pos=unpack('<IIII',data,off+8)
        flags,=unpack('<I',data,off+36)
        if raw_size and raw_pos+raw_size>len(data): raise ValueError('invalid section extent')
        if flags & 0x20000000:
            sections.append((name,base+rva,min(raw_size,size or raw_size),raw_pos))
    return timestamp,sections

def tab(path):
    with path.open(encoding='utf-8',newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game',type=Path);parser.add_argument('reviewed',type=Path)
    parser.add_argument('export',type=Path);parser.add_argument('out',type=Path)
    args=parser.parse_args()
    data=args.game.read_bytes()
    timestamp,sections=read_pe(data)
    done=tab(args.export/'FINISHED.tsv')
    if len(done)!=1 or done[0]['sha256'].lower()!=hashlib.sha256(data).hexdigest():
        raise ValueError('wrong or incomplete Ghidra export')
    if done[0]['image_base'].lower()!='00400000' or not done[0]['language'].startswith('x86:LE:32:'):
        raise ValueError('unexpected Ghidra address basis')
    index=tab(args.export/'functions.tsv')
    if len(index)!=int(done[0]['attempted']): raise ValueError('incomplete function index')
    by_address={int(r['entry'],16):r for r in index}
    if len(index)!=len(by_address): raise ValueError('duplicate Ghidra addresses')
    counts=Counter()
    with args.reviewed.open(encoding='utf-8-sig',newline='') as src, args.out.open('x',encoding='utf-8',newline='') as out:
        wr=csv.writer(out)
        wr.writerow(['address','reviewed_name','section','first_bytes','export_name','body_status','call_convention'])
        seen=set()
        for r in csv.DictReader(src):
            va=int(r['address'],16)
            if va in seen: raise ValueError('duplicate reviewed address')
            seen.add(va)
            matches=[(name,off+va-start,size-(va-start)) for name,start,size,off in sections if start<=va<start+size]
            if len(matches)!=1:
                wr.writerow([r['address'],r['name'],'','', '', 'outside_code',''])
                counts['outside_code']+=1
                continue
            name,off,size=matches[0]
            evidence=by_address.get(va,{})
            status=evidence.get('status','not_function_entry_in_this_export')
            if status=='ok':
                rel=evidence['file']
                if Path(rel).name!=rel or not rel.endswith('.c') or not (args.export/'functions'/rel).is_file():
                    raise ValueError('missing or invalid decompiled artifact')
            wr.writerow([r['address'],r['name'],name,data[off:off+min(12,size)].hex(),evidence.get('name',''),status,evidence.get('calling_convention','')])
            counts[status]+=1
    print('PE timestamp:',timestamp, 'review matches by index status:', dict(counts))
    print('This verifies location and export coverage, not meaning or ABI.')
if __name__=='__main__': main()
