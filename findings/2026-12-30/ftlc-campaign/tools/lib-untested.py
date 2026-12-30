#!/usr/bin/env python3
"""Untested C++ library member-page list generator (APPROXIMATE: matches on page name).
Inputs: matrix/since-members.json + since-members2.json (cppreference "since" member crawl:
        {std: [[cpp/page, title, flag], ...]})  x  tasks/*/batch-result.tsv (tested features)
Run from findings/2026-12-30/ftlc-campaign/:  python3 tools/lib-untested.py [--list]
NOTE: matching is on the page path's first 40 chars with '_' substitution; use as a
      WORKSET GENERATOR, not as an exact audit (a page can be tested under a different name).
"""
import json,glob,sys,collections
m={}
for f in ('matrix/since-members.json','matrix/since-members2.json'):
    for k,v in json.load(open(f)).items(): m.setdefault(k,[]).extend(v)
for k in m: m[k]=[(p[4:] if p.startswith('cpp/') else p,t,f) for p,t,f in m[k]]
tested=set()
def add(s): tested.add(s.strip().lower().replace(' ','_')[:40])
for f in glob.glob('tasks/*.features.txt'):
    for l in open(f):
        c=l.split('\t')
        if len(c)>=2 and 'feature' not in c[0].lower(): add(c[0]); add(c[1])
for f in glob.glob('tasks/*/batch-result.tsv'):
    for l in open(f):
        c=l.split('\t')
        for x in c[:2]: add(x)
excl=('language/','compiler support','symbol index','keyword/','preprocessor/')
tot=collections.Counter(); unt=collections.Counter(); untested=collections.defaultdict(list)
for std,lst in m.items():
    seen=set()
    for p,t,f in lst:
        if any(p.lower().startswith(e) for e in excl): continue
        k=(p,t)
        if k in seen: continue
        seen.add(k); tot[std]+=1
        if p.lower().replace(' ','_')[:40] not in tested:
            unt[std]+=1; untested[std].append(p)
for s in sorted(tot,key=int):
    print(f'C++{s}: member pages {tot[s]} tested {tot[s]-unt[s]} untested {unt[s]}')
print('TOTAL', sum(tot.values()), 'untested', sum(unt.values()),
      '=> batches(20) needed', (sum(unt.values())+19)//20)
if '--list' in sys.argv:
    for s in sorted(untested,key=int):
        for p in untested[s]: print(f'C++{s}\t{p}')
