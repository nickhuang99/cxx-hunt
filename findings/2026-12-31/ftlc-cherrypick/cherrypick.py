#!/usr/bin/env python3
"""Cherry-pick pipeline: take GCC Bugzilla testcases (comment text) -> compile with ftlc 0.5.8 vs g++/clang -> judge.
usage: cherrypick.py gcc --list raw/gcc-list.json --offset 0 --limit 100 [--jobs 8]
"""
import os,re,json,subprocess,sys,time,hashlib
from concurrent.futures import ThreadPoolExecutor
HERE=os.path.dirname(os.path.abspath(__file__))
FTLC='/mnt/sda2/clangdev/ftlc-0.5.8/official/ftlc-x64-linux'
GXX16='/mnt/sda1/gccdev/install/bin/g++'
GXX11='/usr/bin/g++-11'
CLANG='/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++'
GCI='-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++'
TC=os.path.join(HERE,'testcases'); RAW=os.path.join(HERE,'raw')
os.makedirs(TC,exist_ok=True); os.makedirs(RAW,exist_ok=True)
def curl(u):
    for attempt in range(4):
        r=subprocess.run(['curl','-s','-m','60','-6',u],capture_output=True,text=True)
        if r.stdout and r.stdout.lstrip().startswith('{'):
            return r.stdout
        time.sleep(1.5*(attempt+1))
    return r.stdout
def extract_code(comments):
    """take the first realistic code block: '--- name ---' section, fenced ``` or indented block."""
    cands=[]
    for t in comments:
        # section style: line like '--- test.cc ---'
        parts=re.split(r'^---.*?---\s*$', t, flags=re.M)
        if len(parts)>1:
            for seg in parts[1:]:
                seg=seg.split('\n$ ')[0]
                cands.append(seg)
        for m in re.finditer(r'```(?:cpp|c\+\+|c|C)?\s*\n(.*?)```', t, re.S):
            cands.append(m.group(1))
        lines=t.splitlines(); buf=[]
        for ln in lines+['']:
            if ln.startswith('    ') or ln.startswith('\t'):
                buf.append(ln[4:] if ln.startswith('    ') else ln[1:])
            else:
                if len(buf)>=3: cands.append('\n'.join(buf))
                buf=[]
    def score(c):
        s=0
        if re.search(r'\b(int|void|struct|template|class|auto)\b',c): s+=2
        if 'main' in c: s+=3
        if '#include' in c: s+=1
        if re.search(r'^\s*\w+\.\w+:\d+:',c,re.M): s-=5
        if re.search(r'^\$ ',c,re.M): s-=2
        if len(c)<30: s-=3
        if len(c)>8000: s-=3
        return s
    cands=[c for c in cands if c and c.strip()]
    if not cands: return None
    cands.sort(key=score,reverse=True)
    return cands[0]
def run(cmd,cwd,t=25):
    e=dict(os.environ); e['FTLC_NOCACHE']='1'
    try:
        r=subprocess.run(cmd,capture_output=True,text=True,env=e,timeout=t,cwd=cwd)
        return r.returncode, r.stdout, r.stderr
    except subprocess.TimeoutExpired: return -98,'','TIMEOUT'
def one(bug, idx):
    bid=bug['id']; title=(bug.get('summary') or '')[:200]
    comp=bug.get('component','c++'); isc = comp=='c'
    txt=curl(f'https://gcc.gnu.org/bugzilla/rest.cgi/bug/{bid}/comment')
    try: cs=[c['text'] for c in json.loads(txt)['bugs'][str(bid)]['comments']]
    except Exception: return dict(id=bid,title=title,verdict='NODATA',note='comment fetch fail')
    code=extract_code(cs)
    if not code: return dict(id=bid,title=title,verdict='NOCODE',note='no code block')
    ext='c' if isc else 'cpp'
    p=os.path.join(TC,f'gcc-{bid}.{ext}'); open(p,'w').write(code)
    std='c11' if isc else 'c++17'
    # quick tries of several std levels for C++ (take the first in which gcc and clang both succeed)
    variants=['c11'] if isc else ['c++17','c++20','c++23','c++14','c++11']
    best=None
    for st in variants:
        wd=os.path.join('/tmp','cp-'+str(bid)); os.makedirs(wd,exist_ok=True)
        fflag = f'-std={st}'
        rf=run([FTLC,fflag,'-O0','-c',p,'-o',os.path.join(wd,'f.o')],wd)
        if isc:
            # gcc (C) for C bugs: use g++ path? use gcc from install
            rg=run(['/mnt/sda1/gccdev/install/bin/gcc',fflag,'-O0','-c',p,'-o',os.path.join(wd,'g.o')],wd)
            rc=run([CLANG.replace('clang++','clang'),fflag,'-O0','-c',p,'-o',os.path.join(wd,'c.o')],wd)
        else:
            rg=run([GXX16,fflag,'-O0','-c',p,'-o',os.path.join(wd,'g.o')],wd)
            rc=run([CLANG,fflag,'-O0','-c',p,'-o',os.path.join(wd,'c.o')],wd)
        row=dict(id=bid,title=title,source='gcc',comp=comp,std=st,path=p,
                 rc_f=rf[0],rc_g=rg[0],rc_c=rc[0], err_f=(rf[2].splitlines()[:1] or [''])[0][:160],
                 err_g=(rg[2].splitlines()[:1] or [''])[0][:160], err_c=(rc[2].splitlines()[:1] or [''])[0][:160])
        best=row
        if rg[0]==0 and rc[0]==0: break   # gcc & clang both accept -> settle at this std
        if rf[0]!=0 and rg[0]!=0 and rc[0]!=0: break # all reject -> settle
    # behavior check: 3-way compare ftlc vs g++16 vs clang22 when all accept
    try:
        if best and best['rc_f']==0 and best['rc_g']==0 and best['rc_c']==0:
            wd=os.path.join('/tmp','cp-'+str(bid)); os.makedirs(wd,exist_ok=True)
            fflag=f"-std={best['std']}"
            verdicts=[]
            for O in ('-O0','-O2'):
                xf=os.path.join(wd,'f'+O); xg=os.path.join(wd,'g'+O); xc=os.path.join(wd,'c'+O)
                run([FTLC,fflag,O,p,'-o',xf],wd)
                run([GXX16,fflag,O]+GCI.split()+[p,'-o',xg],wd)
                run([CLANG,fflag,O]+GCI.split()+[p,'-o',xc],wd)
                if os.path.exists(xf) and os.path.exists(xg) and os.path.exists(xc):
                    rf2=run([xf],wd,t=10); rg2=run([xg],wd,t=10); rc2=run([xc],wd,t=10)
                    sameg = (rf2[0]==rg2[0] and rf2[1]==rg2[1])
                    samec = (rf2[0]==rc2[0] and rf2[1]==rc2[1])
                    best['run_eq_'+O[1:]] = {'vs_gcc':sameg,'vs_clang':samec}
                    if not sameg and not samec:
                        verdicts.append('ftlc-differs-BOTH')
                        best['run_diff_'+O[1:]]={'ftlc':[rf2[0],rf2[1][:200]],'gcc':[rg2[0],rg2[1][:200]],'clang':[rc2[0],rc2[1][:200]]}
                    elif not sameg:
                        verdicts.append('ftlc-differs-gcc-only')
                    elif not samec:
                        verdicts.append('ftlc-differs-clang-only')
                else:
                    best['run_eq_'+O[1:]]=None
            if 'ftlc-differs-BOTH' in verdicts: best['verdict']='WRONG-OUTPUT'
            elif verdicts and all(v=='ftlc-differs-gcc-only' for v in verdicts): best['verdict']='AGREES-CLANG'
            elif verdicts and all(v=='ftlc-differs-clang-only' for v in verdicts): best['verdict']='AGREES-GCC'
            else: best['verdict']='SAME'
        elif best and best['rc_f'] is not None:
            if best['rc_f']==0 and best['rc_g']!=0 and best['rc_c']!=0: best['verdict']='ACCEPTS-INVALID'
            elif best['rc_f']!=0 and best['rc_g']==0 and best['rc_c']==0: best['verdict']='REJECTS-VALID'
            elif best['rc_f']!=0 and (best['rc_g']==0 or best['rc_c']==0): best['verdict']='REJECTS-VALID-MAYBE'
            elif best['rc_f']==0 and (best['rc_g']!=0 or best['rc_c']!=0): best['verdict']='ACCEPTS-DIFF'
            else: best['verdict']='SAME-FAIL'
    except Exception as e:
        best['verdict']='ERR'
    return best
if __name__=='__main__':
    args=sys.argv[1:]
    src=args[0] if args else 'gcc'
    listf=args[args.index('--list')+1] if '--list' in args else os.path.join(RAW,'gcc-list.json')
    off=int(args[args.index('--offset')+1]) if '--offset' in args else 0
    lim=int(args[args.index('--limit')+1]) if '--limit' in args else 100
    jobs=int(args[args.index('--jobs')+1]) if '--jobs' in args else 4
    bugs=json.load(open(listf)) if listf.endswith('.json') else [json.loads(l) for l in open(listf)]
    bugs=sorted(bugs,key=lambda x:x.get('creation_time') or '',reverse=True)[off:off+lim]
    t0=time.time()
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        res=list(ex.map(lambda t: one(t[1],t[0]), enumerate(bugs)))
    out=os.path.join(HERE,f'out/{src}-{off}-{off+len(bugs)}.json')
    json.dump(res,open(out,'w'))
    from collections import Counter
    print('done',len(res),Counter(r['verdict'] if 'verdict' in r else ('WRONG-OUTPUT' if r['rc_f']==0 and r['rc_g']==0 and r['rc_c']==0 else ('REJECTS-VALID' if r['rc_f']!=0 and r['rc_g']==0 else ('ACCEPTS-INVALID' if r['rc_f']==0 and r['rc_g']!=0 and r['rc_c']!=0 else 'SAME/OTHER'))) for r in res), 'sec',int(time.time()-t0))
