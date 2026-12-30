#!/usr/bin/env python3
"""Build suite/manifest.tsv from tasks/*/batch-result.tsv (one row per tested case).
Columns: case_id kind std batch dir src flags baseline_verdict baseline_ftlc_rc gcc_cc clang_cc"""
import glob,os,re,csv,sys
BASE=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T=os.path.join(BASE,'tasks')
def slug(s):
    s=s.lower(); s=re.sub(r'[^a-z0-9]+','-',s).strip('-'); return s
def std_of(b):
    m=re.match(r'cpp(\d+)',b); return 'c++'+m.group(1)
def kind_of(b):
    if '-lang-' in b: return 'lang'
    if b.startswith('cpp11-batch'): return 'lang'   # cpp11 batches: matched by table below
    return 'lib'
# cpp11-batch-01..05 are mixed lang+lib; classify per row by membership in lang raw table
langnames={}
for s in ['11','14','17','20','23','26']:
    for l in open(os.path.join(BASE,'matrix',f'cpp{s}-lang-raw.tsv')):
        c=l.split('\t')
        if len(c)<2 or 'paper' in c[1].lower(): continue
        n=re.sub(r'\s+',' ',c[0].strip().lower()); n=re.sub(r'(\s*\(ftm\)\*?)+','',n); n=re.sub(r'\*+','',n).strip()
        if n: langnames.setdefault(s,set()).add(n)
def norm(s):
    s=re.sub(r'\s+',' ',s.strip().lower()); s=re.sub(r'(\s*\(ftm\)\*?)+','',s); return re.sub(r'\*+','',s).strip()
rows=[]; seen=set()
for f in sorted(glob.glob(os.path.join(T,'*','batch-result.tsv'))):
    b=os.path.basename(os.path.dirname(f)); std=std_of(b)
    R=[l.rstrip('\n').split('\t') for l in open(f) if len(l.rstrip('\n').split('\t'))>=8]
    R=[c for c in R if c[7].strip()!='verdict']
    D=sorted(d for d in os.listdir(os.path.dirname(f)) if os.path.isdir(os.path.join(os.path.dirname(f),d)) and os.path.exists(os.path.join(os.path.dirname(f),d,'case.cpp')))
    n=0
    for i,c in enumerate(R):
        fid=c[0].strip(); name=c[1].strip(); n+=1
        hit=None
        if fid in D: hit=fid
        else:
            sf=slug(fid); sn=slug(name)
            cands=[d for d in D if sf and (d==sf or d.startswith(sf+'-') or ('-'+sf) in d or d==sn or sn.startswith(d) or (len(d)>5 and d in sn))]
            if len(cands)==1: hit=cands[0]
            elif len(D)==len(R): hit=D[i]
        if not hit: sys.exit(f'unresolved {b}/{fid}')
        rel=os.path.join('tasks',b,hit,'case.cpp')
        k='lang' if (('-lang-' in b) or (b.startswith('cpp11-batch') and (norm(name) in langnames.get(std[3:],set()) or norm(fid) in langnames.get(std[3:],set())))) else 'lib'
        cid=f'{b}/{hit}'
        if cid in seen: cid=f'{b}/{hit}#{i}'
        seen.add(cid)
        # extra translation units used by the worker's own command (only case.cpp multi-file case known: tu2.cpp)
        extra=''
        cmdp=os.path.join(os.path.dirname(f),hit,'cmd.txt')
        if os.path.exists(cmdp):
            import re as _re
            for line in open(cmdp):
                if 'case.cpp' in line and ('$FTLC' in line or 'ftlc' in line):
                    ex=sorted({t for t in _re.findall(r'[\w.-]+\.cpp', line) if t!='case.cpp' and os.path.exists(os.path.join(os.path.dirname(f),hit,t))})
                    extra=' '.join(ex); break
        rows.append([cid,k,std,b,hit,rel,'-std='+std+' -O0',c[7].strip(),c[5].strip(),c[3].strip(),c[4].strip(),extra])
out=os.path.join(BASE,'suite','manifest.tsv')
with open(out,'w',newline='') as fo:
    w=csv.writer(fo,delimiter='\t',lineterminator='\n')
    w.writerow(['case_id','kind','std','batch','dir','src','flags','baseline_verdict','baseline_ftlc_rc','gcc_cc','clang_cc','extra'])
    w.writerows(rows)
print('manifest rows',len(rows),'lang',sum(1 for r in rows if r[1]=='lang'),'lib',sum(1 for r in rows if r[1]=='lib'))
