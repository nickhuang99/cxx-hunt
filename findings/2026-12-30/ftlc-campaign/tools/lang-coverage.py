#!/usr/bin/env python3
"""Language-feature coverage per C++ version (matrix raw x tested batch rows).
Run from findings/2026-12-30/ftlc-campaign/:  python3 tools/lang-coverage.py"""
import glob,re,collections
def norm(s):
    s=re.sub(r'\s+',' ',s.strip().lower())
    s=re.sub(r'(\s*\(ftm\)\*?)+','',s); s=re.sub(r'\*+','',s).strip(); return s
tbl={}
for std in ['11','14','17','20','23','26']:
    names=[]
    for l in open(f'matrix/cpp{std}-lang-raw.tsv'):
        c=l.split('\t')
        if len(c)<2 or 'paper' in c[1].lower(): continue
        n=norm(c[0])
        if n: names.append(n)
    tbl[std]=set(names)
tested={s:set() for s in tbl}; verd=collections.defaultdict(collections.Counter)
for p in glob.glob('tasks/*/batch-result.tsv'):
    std=p.split('/')[1].split('-')[0].replace('cpp','')
    if std not in tbl: continue
    for l in open(p):
        c=l.rstrip('\n').split('\t')
        if len(c)<8: continue
        for k in (norm(c[0]),norm(c[1])):
            if k in tbl[std]: tested[std].add(k); verd[std][c[7].strip()]+=1; break
for s in ['11','14','17','20','23','26']:
    miss=sorted(tbl[s]-tested[s])
    print(f'C++{s} lang total {len(tbl[s])} tested {len(tested[s])} missing {len(miss)} {miss} | {dict(verd[s])}')
print('TOTAL', sum(len(tbl[s]) for s in tbl), 'missing', sum(len(tbl[s]-tested[s]) for s in tbl))
