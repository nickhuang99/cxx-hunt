#!/usr/bin/env python3
"""Compare two run-suite TSVs: same_pass / same_fail / FIXED / REGRESSION."""
import sys,collections
def load(p):
    out={}
    for i,l in enumerate(open(p)):
        if i==0: continue
        c=l.rstrip('\n').split('\t'); out[c[0]]=c
    return out
a=load(sys.argv[1]); b=load(sys.argv[2])
c=collections.Counter(); reg=[]; fixed=[]; stale=[]
for k in a:
    ra=a[k][4]; rb=b[k][4] if k in b else 'MISSING'
    if ra=='0' and rb=='0': c['same_pass']+=1
    elif ra!='0' and rb!='0': c['same_fail']+=1
    elif ra=='0' and rb!='0':
        if b[k][3]=='EXPECTATION-STALE': c['EXPECTATION-STALE']+=1; stale.append(k)
        else: c['REGRESSION']+=1; reg.append(k)
    else: c['FIXED']+=1; fixed.append(k)
print('A=',sys.argv[1],'B=',sys.argv[2])
for k in ('same_pass','same_fail','FIXED','REGRESSION','EXPECTATION-STALE'): print(f'{k}={c[k]}')
for k in stale: print(' EXPECTATION-STALE',k)
for k in reg: print(' REGRESSION',k)
for k in fixed: print(' FIXED',k)
