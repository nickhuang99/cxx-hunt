#!/usr/bin/env python3
"""LLVM GitHub issues -> ftlc 0.5.8 vs g++/clang judgement. usage: cherrypick_llvm.py --offset 0 --limit 100 --jobs 4"""
import os,re,json,subprocess,sys,time
from concurrent.futures import ThreadPoolExecutor
HERE=os.path.dirname(os.path.abspath(__file__))
FTLC='/mnt/sda2/clangdev/ftlc-0.5.8/official/ftlc-x64-linux'
GXX16='/mnt/sda1/gccdev/install/bin/g++'
CLANG='/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++'
GCI='-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++'
TC=os.path.join(HERE,'testcases')
def extract(body):
    cands=[]
    for m in re.finditer(r'```(?:cpp|c\+\+|c\+\+17|c\+\+20|C\+\+|c)?\s*\n(.*?)```', body, re.S):
        cands.append(m.group(1))
    def score(c):
        s=0
        if re.search(r'\b(int|void|struct|template|class|auto)\b',c): s+=2
        if 'main' in c: s+=2
        if '#include' in c: s+=1
        if re.search(r'^#\s*include\s*<',c,re.M): s+=1
        # llvm IR snippets rank low
        if re.search(r'\b(define|declare|@\w+|%[\w.]+ =)\b',c) and 'llvm.' in c: s-=8
        if re.search(r'^\s*(ModuleID|source_filename|target datalayout)',c,re.M): s-=8
        if len(c)<40: s-=3
        if len(c)>8000: s-=3
        return s
    cands=[c for c in cands if c.strip()]
    if not cands: return None
    cands.sort(key=score,reverse=True)
    c=cands[0]
    if re.search(r'\b(define|declare)\s+[\w%.*@ ]+\s*@|source_filename|target datalayout',c): return None
    return c
def run(cmd,cwd,t=25):
    e=dict(os.environ); e['FTLC_NOCACHE']='1'
    try:
        r=subprocess.run(cmd,capture_output=True,text=True,env=e,timeout=t,cwd=cwd)
        return r.returncode,r.stdout,r.stderr
    except subprocess.TimeoutExpired: return -98,'','TIMEOUT'
def one(bug):
    bid=bug['id']; title=(bug.get('title') or '')[:200]; body=bug.get('body') or ''
    code=extract(body)
    if not code: return dict(id=bid,title=title,source='llvm',verdict='NOCODE')
    p=os.path.join(TC,f'llvm-{bid}.cpp'); open(p,'w').write(code)
    wd=os.path.join('/tmp','cp-llvm-'+str(bid)); os.makedirs(wd,exist_ok=True)
    best=None
    for st in ('c++17','c++20','c++23','c++14','c++11'):
        wd2=os.path.join(wd,st); os.makedirs(wd2,exist_ok=True)
        ff=f'-std={st}'
        rf=run([FTLC,ff,'-O0','-c',p,'-o',wd2+'/f.o'],wd2)
        rg=run([GXX16,ff,'-O0']+GCI.split()+['-c',p,'-o',wd2+'/g.o'],wd2)
        rc=run([CLANG,ff,'-O0']+GCI.split()+['-c',p,'-o',wd2+'/c.o'],wd2)
        best=dict(id=bid,title=title,source='llvm',std=st,path=p,rc_f=rf[0],rc_g=rg[0],rc_c=rc[0],
          err_f=(rf[2].splitlines()[:1] or [''])[0][:160],err_g=(rg[2].splitlines()[:1] or [''])[0][:160],err_c=(rc[2].splitlines()[:1] or [''])[0][:160])
        if rg[0]==0 and rc[0]==0: break
        if rf[0]!=0 and rg[0]!=0 and rc[0]!=0: break
    try:
        if best['rc_f']==0 and best['rc_g']==0 and best['rc_c']==0:
            fflag=f"-std={best['std']}"; verdicts=[]
            for O in ('-O0','-O2'):
                xf=wd+'/f'+O; xg=wd+'/g'+O; xc=wd+'/c'+O
                run([FTLC,fflag,O,p,'-o',xf],wd); run([GXX16,fflag,O]+GCI.split()+[p,'-o',xg],wd); run([CLANG,fflag,O]+GCI.split()+[p,'-o',xc],wd)
                if os.path.exists(xf) and os.path.exists(xg) and os.path.exists(xc):
                    rf2=run([xf],wd,t=10); rg2=run([xg],wd,t=10); rc2=run([xc],wd,t=10)
                    sg=(rf2[0]==rg2[0] and rf2[1]==rg2[1]); sc=(rf2[0]==rc2[0] and rf2[1]==rc2[1])
                    best['run_eq_'+O[1:]]={'vs_gcc':sg,'vs_clang':sc}
                    if not sg and not sc: verdicts.append('BOTH'); best['run_diff_'+O[1:]]={'ftlc':[rf2[0],rf2[1][:200]],'gcc':[rg2[0],rg2[1][:200]],'clang':[rc2[0],rc2[1][:200]]}
                    elif not sg: verdicts.append('gcc-only')
                    elif not sc: verdicts.append('clang-only')
            if 'BOTH' in verdicts: best['verdict']='WRONG-OUTPUT'
            elif verdicts and all(v=='gcc-only' for v in verdicts): best['verdict']='AGREES-CLANG'
            elif verdicts and all(v=='clang-only' for v in verdicts): best['verdict']='AGREES-GCC'
            else: best['verdict']='SAME'
        elif best['rc_f']==0 and best['rc_g']!=0 and best['rc_c']!=0: best['verdict']='ACCEPTS-INVALID'
        elif best['rc_f']!=0 and best['rc_g']==0 and best['rc_c']==0: best['verdict']='REJECTS-VALID'
        elif best['rc_f']!=0 and (best['rc_g']==0 or best['rc_c']==0): best['verdict']='REJECTS-VALID-MAYBE'
        elif best['rc_f']==0 and (best['rc_g']!=0 or best['rc_c']!=0): best['verdict']='ACCEPTS-DIFF'
        else: best['verdict']='SAME-FAIL'
    except Exception: best['verdict']='ERR'
    return best
if __name__=='__main__':
    args=sys.argv[1:]
    lst=args[args.index('--list')+1] if '--list' in args else os.path.join(HERE,'raw','llvm-list.json')
    off=int(args[args.index('--offset')+1]) if '--offset' in args else 0
    lim=int(args[args.index('--limit')+1]) if '--limit' in args else 100
    jobs=int(args[args.index('--jobs')+1]) if '--jobs' in args else 4
    bugs=json.load(open(lst)); bugs=sorted(bugs,key=lambda x:x.get('creation_time') or '',reverse=True)[off:off+lim]
    t0=time.time()
    with ThreadPoolExecutor(max_workers=jobs) as ex: res=list(ex.map(one,bugs))
    json.dump(res,open(os.path.join(HERE,f'out/llvm-{off}-{off+len(bugs)}.json'),'w'))
    from collections import Counter
    print('done',len(res),Counter(r.get('verdict') for r in res),'sec',int(time.time()-t0))
