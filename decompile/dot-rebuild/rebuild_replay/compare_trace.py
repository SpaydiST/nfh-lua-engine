#!/usr/bin/env python3
"""Compare two independent, complete XML game-logic traces; never executes either game."""
import argparse
from itertools import zip_longest
from pathlib import Path
import sys
import xml.etree.ElementTree as ET

MAX_BYTES=32<<20
class NoDtd(ET.TreeBuilder):
    def doctype(self, name, pubid, system):
        raise ValueError('DOCTYPE is not accepted')

def load(path):
    with path.open('rb') as f:
        data=f.read(MAX_BYTES+1)
    if len(data)>MAX_BYTES: raise ValueError('oversized trace')
    return ET.fromstring(data, parser=ET.XMLParser(target=NoDtd()))

def tokens(tree):
    # Avoid recursion depth issues and retain hierarchy and event order.
    todo=[('enter',tree)]
    while todo:
        mode,e=todo.pop()
        if mode=='enter':
            yield (mode,e.tag,tuple(sorted(e.attrib.items())),e.text if e.text and not e.text.isspace() else '')
            todo.append(('leave',e))
            todo.extend(('enter',c) for c in reversed(e))
        else:
            yield (mode,e.tag,e.tail if e.tail and not e.tail.isspace() else '')

def compare(lhs, rhs):
    a,b=load(lhs),load(rhs)
    for root in (a,b):
        levels=list(root.iter('level'))
        times=list(root.iter('time'))
        if not levels or not times or any('value' not in e.attrib or 'seed' not in e.attrib for e in levels):
            raise ValueError('no complete level/seed and time markers')
        for e in times:
            if 'value' not in e.attrib: raise ValueError('missing time value')
            int(e.attrib['value'],10)
    tick=None
    for i,(expected,actual) in enumerate(zip_longest(tokens(a),tokens(b)),1):
        if expected!=actual: return (i,tick,expected,actual)
        if expected[:2]==('enter','time'): tick=dict(expected[2])['value']
    return None

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('reference',type=Path);p.add_argument('candidate',type=Path)
    args=p.parse_args()
    try:
        diff=compare(args.reference,args.candidate)
    except (OSError,ValueError,ET.ParseError) as err:
        print(f'Invalid input: {err}',file=sys.stderr)
        return 2
    if diff is not None:
        i,tick,a,b=diff
        print(f'DIVERGENCE at token {i}, last matched tick {tick}')
        print(f' reference: {a}\n candidate: {b}')
        return 1
    print('MATCH for these trace files only (not a release readiness proof)')
    return 0
if __name__=='__main__': sys.exit(main())
