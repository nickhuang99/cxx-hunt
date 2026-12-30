#!/usr/bin/env python3
"""Gate runner for the official-issue regression suite (Search Bot's layout: manifest.tsv 14 cols, cases/<id>/case0.cpp).
usage: run-issue-suite.py <suite_dir> --ftlc BIN [--state closed|open|all] [--compile-std c++23] [--jobs 8] --out out.tsv [--gcc-compare]"""
import csv,os,subprocess,sys,json,time
from concurrent.futures import ThreadPoolExecutor
def main():
    a=sys.argv[1:]; S=a[0]
    bin_=a[a.index('--ftlc')+1]; state=a[a.index('--state')+1] if '--state' in a else 'closed'
    jobs=int(a[a.index('--jobs')+1]) if '--jobs' in a else 8
    out=a[a.index('--out')+1] if '--out' in a else os.path.join(S,f'gate-{state}.tsv')
    gcc_cmp='--gcc-compare' in a; tmo=int(a[a.index('--timeout')+1]) if '--timeout' in a else 25
    rows=list(csv.DictReader(open(os.path.join(S,'manifest.tsv'),encoding='utf-8'),delimiter='\t'))
    if state!='all': rows=[r for r in rows if r['state']==state]
    def one(r):
        cf=r['case_file']
        if not cf: return dict(r,compile_rc='NOCODE',run_rc='',out='',err='',stdout_md5='',ftlc_rc='',gcc_rc='',clang_rc='')
        p=os.path.join(S,cf)
        if not os.path.isfile(p): return dict(r,compile_rc='MISSING',run_rc='',out='',err='',stdout_md5='',ftlc_rc='',gcc_rc='',clang_rc='')
        wd='/tmp/gate-'+str(r['issue']); os.makedirs(wd,exist_ok=True)
        exe=os.path.join(wd,'bin')
        std=r.get('std','') or ''; std=std.replace('std=/','c++') if std.startswith('std=/') else 'c++23'
        if std=='c++c23' or std=='c23': std='c++23'
        e=dict(os.environ); e['FTLC_NOCACHE']='1'; e['LD_LIBRARY_PATH']='/mnt/sda1/gccdev/install/lib64'
        try:
            pr=subprocess.run([bin_,f'-std={std}',p,'-o',exe],capture_output=True,text=True,timeout=tmo,env=e)
            crc=pr.returncode; err=pr.stderr[:400].replace('\n',' ').replace('\t',' ')
        except Exception as ex:
            crc='TIMEOUT'; err=str(ex)[:100]
        rrc=''; so=''
        if crc==0:
            try:
                q=subprocess.run([exe],capture_output=True,text=True,timeout=8)
                rrc=q.returncode; so=q.stdout[:200].replace('\n','|')
            except Exception: rrc='RUNERR'
        res=dict(r,compile_rc=crc,run_rc=rrc,out=so,err=err)
        # gcc compare (same std)
        if gcc_cmp:
            GCI='-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -L/mnt/sda1/gccdev/install/lib64'
            try:
                gx=os.path.join(wd,'gbin')
                gr=subprocess.run(['/mnt/sda1/gccdev/install/bin/g++',f'-std={std}','-O0',p,'-o',gx],capture_output=True,text=True,timeout=tmo,env=e)
                res['gcc_rc']=gr.returncode
                res['gcc_err']=(gr.stderr.splitlines()[:1] or [''])[0][:200].replace('\t',' ')
                if gr.returncode==0 and crc==0:
                    try:
                        qg=subprocess.run([gx],capture_output=True,text=True,timeout=8)
                        res['gcc_run_rc']=qg.returncode
                        res['out_same']= (qg.stdout[:200].replace('\n','|')==so and qg.returncode==rrc)
                    except Exception: res['gcc_run_rc']='RUNERR'
            except Exception as ex: res['gcc_rc']='TIMEOUT'
        return res
    t0=time.time()
    with ThreadPoolExecutor(max_workers=jobs) as ex: res=list(ex.map(one,rows))
    cols=['issue','state','category','title','std','compile_rc','run_rc','out','err','gcc_rc','out_same']
    with open(out,'w',newline='',encoding='utf-8') as f:
        w=csv.DictWriter(f,fieldnames=cols+[c for c in ('gcc_err','gcc_run_rc') if gcc_cmp],delimiter='\t',extrasaction='ignore'); w.writeheader(); w.writerows(res)
    from collections import Counter
    print('rows',len(res),'state',state,'sec',int(time.time()-t0))
    print('compile_rc',dict(Counter(str(x['compile_rc']) for x in res)))
    if gcc_cmp:
        c=Counter()
        for x in res:
            f=x['compile_rc']; g=x.get('gcc_rc')
            if f==0 and g==0: c['both_ok']+=1
            elif f==0 and g!=0: c['ftlc_ok_gcc_reject']+=1
            elif f!=0 and g==0: c['gcc_ok_ftlc_reject']+=1
            elif f!=0 and g!=0: c['both_reject']+=1
            else: c['other']+=1
        print('vs gcc',dict(c))
        print('run out same',dict(Counter(str(x.get('out_same')) for x in res)))
if __name__=='__main__': main()
