#!/usr/bin/env python3
"""Batch-2 cherry-pick (improved): GCC c++ rejects-valid/accepts-invalid + LLVM clang:frontend.
Improvements vs batch1:
 - GCC list = raw/gcc-list-frontend-2.json (all component=c++, keywords in {rejects-valid, accepts-invalid})
 - code extraction: prefer blocks with main/#include; when none found, fetch bug attachments
 - LLVM list = raw/llvm-list-frontend-2.json (label clang:frontend only)
usage: batch2.py [gcc|llvm] --offset 0 --limit 100 --jobs 8
"""
import os,re,json,subprocess,sys,time
from concurrent.futures import ThreadPoolExecutor
HERE=os.path.dirname(os.path.abspath(__file__))
FTLC='/mnt/sda2/clangdev/ftlc-0.5.8/official/ftlc-x64-linux'
GXX16='/mnt/sda1/gccdev/install/bin/g++'
GCC16='/mnt/sda1/gccdev/install/bin/gcc'
CLANG='/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++'
CLANGC='/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang'
GCI='-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++'
TC=os.path.join(HERE,'testcases'); RAW=os.path.join(HERE,'raw')
os.makedirs(TC,exist_ok=True); os.makedirs(RAW,exist_ok=True)

def curl(u):
    for attempt in range(4):
        r=subprocess.run(['curl','-s','-m','60','-6',u],capture_output=True,text=True)
        if r.stdout and (r.stdout.lstrip().startswith('{') or r.stdout.lstrip().startswith('[')):
            return r.stdout
        time.sleep(1.5*(attempt+1))
    return r.stdout

def blocks_of(t):
    """all candidate code blocks in one text"""
    out=[]
    for m in re.finditer(r'```(?:cpp|c\+\+|c\+\+17|c\+\+20|c\+\+23|c|C)?\s*\n(.*?)```', t, re.S):
        out.append(m.group(1))
    parts=re.split(r'^---.*?---\s*$', t, flags=re.M)
    if len(parts)>1:
        for seg in parts[1:]:
            seg=seg.split('\n$ ')[0]
            out.append(seg)
    lines=t.splitlines(); buf=[]
    for ln in lines+['']:
        if ln.startswith('    ') or ln.startswith('\t'):
            buf.append(ln[4:] if ln.startswith('    ') else ln[1:])
        else:
            if len(buf)>=3: out.append('\n'.join(buf))
            buf=[]
    return [c for c in out if c and c.strip()]

def score(c):
    s=0
    if re.search(r'\b(int|void|struct|template|class|auto)\b',c): s+=2
    if re.search(r'\bmain\s*\(',c): s+=5
    if '#include' in c: s+=3
    if re.search(r'\b(define|declare)\s+[\w%.*@ ]+\s*@|source_filename|target datalayout',c): s-=10
    if re.search(r'^\s*\w+\.\w+:\d+:',c,re.M): s-=5
    if re.search(r'^\$ ',c,re.M): s-=2
    if len(c)<30: s-=3
    if len(c)>8000: s-=3
    if re.search(r'^\s*(//|/\*)\s*(g\+\+|gcc|clang|error|warning)',c,re.M): s-=2
    return s

def extract_from_comments(comments):
    cands=[]
    for t in comments: cands+=blocks_of(t)
    cands.sort(key=score,reverse=True)
    return cands[0] if cands else None

def attachment_code(bid):
    """try bugzilla attachments; return first attachment that looks like source"""
    txt=curl(f'https://gcc.gnu.org/bugzilla/rest.cgi/bug/{bid}/attachment')
    try: atts=json.loads(txt)['bugs'][str(bid)]
    except Exception: return None
    best=None
    for a in atts[:8]:
        fid=a.get('id'); fn=(a.get('file_name') or '').lower()
        if not (fn.endswith(('.cpp','.cc','.cxx','.c','.h','.hpp','.txt')) or a.get('is_patch')==0):
            continue
        if a.get('is_obsolete'): continue
        data=curl(f'https://gcc.gnu.org/attachment.cgi?id={fid}')
        if data and ('main' in data or '#include' in data):
            if not fn.endswith('.patch') and 'diff --git' not in data:
                if best is None or score(data)>score(best): best=data
    return best

def run(cmd,cwd,t=25):
    e=dict(os.environ); e['FTLC_NOCACHE']='1'
    try:
        r=subprocess.run(cmd,capture_output=True,text=True,env=e,timeout=t,cwd=cwd)
        return r.returncode,r.stdout,r.stderr
    except subprocess.TimeoutExpired: return -98,'','TIMEOUT'

def judge(bid,title,comp,code,p,wd):
    best=None
    isc = comp=='c'
    if isc:
        variants=['c11']
        ext='c'
    else:
        variants=['c++17','c++20','c++23','c++14','c++11']
    for st in variants:
        wd2=os.path.join(wd,st); os.makedirs(wd2,exist_ok=True)
        ff=f'-std={st}'
        rf=run([FTLC,ff,'-O0','-c',p,'-o',wd2+'/f.o'],wd2)
        if isc:
            rg=run([GCC16,ff,'-O0','-c',p,'-o',wd2+'/g.o'],wd2)
            rc=run([CLANGC,ff,'-O0','-c',p,'-o',wd2+'/c.o'],wd2)
        else:
            rg=run([GXX16,ff,'-O0']+GCI.split()+['-c',p,'-o',wd2+'/g.o'],wd2)
            rc=run([CLANG,ff,'-O0']+GCI.split()+['-c',p,'-o',wd2+'/c.o'],wd2)
        best=dict(id=bid,title=title,source='gcc' if comp else 'llvm',comp=comp,std=st,path=p,
                  rc_f=rf[0],rc_g=rg[0],rc_c=rc[0],
                  err_f=(rf[2].splitlines()[:1] or [''])[0][:160],
                  err_g=(rg[2].splitlines()[:1] or [''])[0][:160],
                  err_c=(rc[2].splitlines()[:1] or [''])[0][:160])
        if rg[0]==0 and rc[0]==0: break
        if rf[0]!=0 and rg[0]!=0 and rc[0]!=0: break
    try:
        if best['rc_f']==0 and best['rc_g']==0 and best['rc_c']==0:
            ff=f"-std={best['std']}"; verdicts=[]
            for O in ('-O0','-O2'):
                xf=os.path.join(wd,'f'+O); xg=os.path.join(wd,'g'+O); xc=os.path.join(wd,'c'+O)
                if isc:
                    run([FTLC,ff,O,p,'-o',xf],wd); run([GCC16,ff,O,p,'-o',xg],wd); run([CLANGC,ff,O,p,'-o',xc],wd)
                else:
                    run([FTLC,ff,O,p,'-o',xf],wd); run([GXX16,ff,O]+GCI.split()+[p,'-o',xg],wd); run([CLANG,ff,O]+GCI.split()+[p,'-o',xc],wd)
                if os.path.exists(xf) and os.path.exists(xg) and os.path.exists(xc):
                    rf2=run([xf],wd,t=10); rg2=run([xg],wd,t=10); rc2=run([xc],wd,t=10)
                    sameg=(rf2[0]==rg2[0] and rf2[1]==rg2[1]); samec=(rf2[0]==rc2[0] and rf2[1]==rc2[1])
                    best['run_eq_'+O[1:]]={'vs_gcc':sameg,'vs_clang':samec}
                    if not sameg and not samec:
                        verdicts.append('BOTH')
                        best['run_diff_'+O[1:]]={'ftlc':[rf2[0],rf2[1][:200]],'gcc':[rg2[0],rg2[1][:200]],'clang':[rc2[0],rc2[1][:200]]}
                    elif not sameg: verdicts.append('gcc-only')
                    elif not samec: verdicts.append('clang-only')
            if 'BOTH' in verdicts: best['verdict']='WRONG-OUTPUT'
            elif verdicts and all(v=='gcc-only' for v in verdicts): best['verdict']='AGREES-CLANG'
            elif verdicts and all(v=='clang-only' for v in verdicts): best['verdict']='AGREES-GCC'
            else: best['verdict']='SAME'
        elif best['rc_f']==0 and best['rc_g']!=0 and best['rc_c']!=0: best['verdict']='ACCEPTS-INVALID'
        elif best['rc_f']!=0 and best['rc_g']==0 and best['rc_c']==0: best['verdict']='REJECTS-VALID'
        elif best['rc_f']!=0 and (best['rc_g']==0 or best['rc_c']==0): best['verdict']='REJECTS-VALID-MAYBE'
        elif best['rc_f']==0 and (best['rc_g']!=0 or best['rc_c']!=0): best['verdict']='ACCEPTS-DIFF'
        else: best['verdict']='SAME-FAIL'
    except Exception as e:
        best['verdict']='ERR'; best['note']=str(e)[:120]
    return best

def one_gcc(bug):
    bid=bug['id']; title=(bug.get('summary') or '')[:200]; comp=bug.get('component','c++')
    txt=curl(f'https://gcc.gnu.org/bugzilla/rest.cgi/bug/{bid}/comment')
    try: cs=[c['text'] for c in json.loads(txt)['bugs'][str(bid)]['comments']]
    except Exception: return dict(id=bid,title=title,source='gcc',comp=comp,verdict='NODATA',note='comment fetch fail')
    code=extract_from_comments(cs); src='comment'
    if not code or 'main' not in code:
        a=attachment_code(bid)
        if a and (not code or score(a)>score(code)): code=a; src='attachment'
    if not code: return dict(id=bid,title=title,source='gcc',comp=comp,verdict='NOCODE',note='no code block')
    ext='c' if comp=='c' else 'cpp'
    p=os.path.join(TC,f'gcc2-{bid}.{ext}'); open(p,'w').write(code)
    wd=os.path.join('/tmp','cp2-'+str(bid)); os.makedirs(wd,exist_ok=True)
    r=judge(bid,title,comp,code,p,wd); r['code_src']=src
    return r

def one_llvm(bug):
    bid=bug['id']; title=(bug.get('title') or '')[:200]; body=bug.get('body') or ''
    cands=blocks_of(body)
    cands=[c for c in cands if not re.search(r'\b(define|declare)\s+[\w%.*@ ]+\s*@|source_filename|target datalayout',c)]
    cands.sort(key=score,reverse=True)
    if not cands: return dict(id=bid,title=title,source='llvm',verdict='NOCODE')
    code=cands[0]
    p=os.path.join(TC,f'llvm2-{bid}.cpp'); open(p,'w').write(code)
    wd=os.path.join('/tmp','cp2l-'+str(bid)); os.makedirs(wd,exist_ok=True)
    r=judge(bid,title,None,code,p,wd); r['code_src']='body'
    return r

if __name__=='__main__':
    args=sys.argv[1:]
    src=args[0] if args else 'gcc'
    lst=args[args.index('--list')+1] if '--list' in args else (os.path.join(RAW,'gcc-list-frontend-2.json') if src=='gcc' else os.path.join(RAW,'llvm-list-frontend-2.json'))
    off=int(args[args.index('--offset')+1]) if '--offset' in args else 0
    lim=int(args[args.index('--limit')+1]) if '--limit' in args else 100
    jobs=int(args[args.index('--jobs')+1]) if '--jobs' in args else 8
    bugs=json.load(open(lst)); bugs=sorted(bugs,key=lambda x:x.get('creation_time') or '',reverse=True)[off:off+lim]
    t0=time.time()
    fn = one_gcc if src=='gcc' else one_llvm
    with ThreadPoolExecutor(max_workers=jobs) as ex: res=list(ex.map(fn,bugs))
    out=os.path.join(HERE,f'out/{src}2-{off}-{off+len(bugs)}.json')
    json.dump(res,open(out,'w'))
    from collections import Counter
    print('done',len(res),Counter(r.get('verdict') for r in res),'sec',int(time.time()-t0),out)
