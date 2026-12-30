#!/usr/bin/env python3
"""Run ftlc-issue-suite-v2 (jrysana fixed-in-0.5.7, 89 rows) against a binary; compare stdin/out.
usage: run-v2-suite.py <suite_dir> --bin NAME=PATH [--bin NAME=PATH ...] [--jobs 8] --out out.tsv
Each issue dir has case0.cpp/case0.c (and possibly extra files). We compile main case file with -std=c++23 (or c++ for .c) at -O0."""
import csv,os,subprocess,sys,time,glob
from concurrent.futures import ThreadPoolExecutor
def main():
    a=sys.argv[1:]; S=a[0]
    bins=[]
    i=0
    while i<len(a):
        if a[i]=='--bin': k,v=a[i+1].split('=',1); bins.append((k,v)); i+=2
        else: i+=1
    jobs=int(a[a.index('--jobs')+1]) if '--jobs' in a else 8
    out=a[a.index('--out')+1] if '--out' in a else os.path.join(S,'v2-run.tsv')
    rows=list(csv.DictReader(open(os.path.join(S,'jrysana-fixed-89.tsv')),delimiter='\t'))
    rows=[r for r in rows if r.get('case_file') and os.path.isfile(os.path.join(S,r['case_file']))]
    def one(r):
        cf=os.path.abspath(os.path.join(S,r['case_file'])); d=os.path.dirname(cf)
        std='c++23' if cf.endswith(('.cpp','.cc','.cxx')) else 'c23'
        files=[cf]+[p for p in sorted(glob.glob(d+'/*')) if p!=cf and p.endswith(('.cpp','.c','.cc','.h','.hpp'))]
        # only pass files that are sources, not headers
        srcs=[p for p in files if p.endswith(('.cpp','.c','.cc'))]
        res=dict(issue=r['issue'], author=r['author'], title=r['title'][:110], case_file=r['case_file'])
        e=dict(os.environ); e['LD_LIBRARY_PATH']='/mnt/sda1/gccdev/install/lib64'; e['FTLC_NOCACHE']='1'
        wd='/tmp/v2gate-'+r['issue']; os.makedirs(wd,exist_ok=True)
        for name,b in bins:
            exe=os.path.join(wd,'bin_'+name)
            try:
                pr=subprocess.run([b,f'-std={std}','-O2']+srcs+['-o',exe],capture_output=True,text=True,timeout=30,env=e,cwd=wd)
                rc=pr.returncode; err=(pr.stderr.strip().splitlines() or [''])[0][:200]
            except Exception as ex: rc='TIMEOUT'; err=str(ex)[:80]
            res[name+'_compile']=rc; res[name+'_err']=err.replace('\t',' ')
            if rc==0:
                try:
                    q=subprocess.run([exe],capture_output=True,text=True,timeout=8,cwd=wd,env=e)
                    res[name+'_runrc']=q.returncode; res[name+'_out']=(q.stdout[:120].replace('\n','|')).replace('\t',' ')
                except Exception: res[name+'_runrc']='ERR'
            else:
                res[name+'_runrc']=''; res[name+'_out']=''
        return res
    t0=time.time()
    with ThreadPoolExecutor(max_workers=jobs) as ex: res=list(ex.map(one,rows))
    keys=['issue','author','title','case_file']
    for name,_ in bins: keys+= [name+'_compile',name+'_runrc',name+'_out',name+'_err']
    with open(out,'w',newline='',encoding='utf-8') as f:
        w=csv.DictWriter(f,fieldnames=keys,delimiter='\t',extrasaction='ignore'); w.writeheader(); w.writerows(res)
    print('rows',len(res),'sec',int(time.time()-t0),'out',out)
    from collections import Counter
    for name,_ in bins:
        c=Counter('ok' if x[name+'_compile']=='0' else 'fail' for x in res)
        print(name, dict(c), 'runrc0:',sum(1 for x in res if x[name+'_compile']=='0' and x[name+'_runrc']==0))
if __name__=='__main__': main()
