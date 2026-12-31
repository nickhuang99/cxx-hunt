#!/usr/bin/env python3
"""run 240-issue corpus against a given ftlc binary -> JSON (same shape as RETEST-060-raw-official.json)"""
import json,re,subprocess,os,sys
from concurrent.futures import ThreadPoolExecutor
F=sys.argv[1]; OUT=sys.argv[2]
issues=json.load(open('/tmp/our-issues-all.json'))
os.makedirs('/tmp/rt0511/r',exist_ok=True)
W='/mnt/sda1/gccdev/install/include/c++/16.2.0'
CI=['-isystem',W,'-isystem',W+'/x86_64-pc-linux-gnu','-isystem',W+'/backward']
G='/mnt/sda1/gccdev/install/bin/g++'
def run(cmd,env=None):
    e=dict(os.environ); e['FTLC_NOCACHE']='1'; e['LD_LIBRARY_PATH']='/mnt/sda1/gccdev/install/lib64'
    if env: e.update(env)
    try:
        r=subprocess.run(cmd,capture_output=True,text=True,env=e,timeout=60)
        es=[l for l in (r.stderr or r.stdout).splitlines() if l.strip()]
        return r.returncode,(es[:1] or [''])[0][:200]
    except Exception as ex: return -99,str(ex)
prev=json.load(open('/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/RETEST-060-raw-official.json'))
prevd={x['n']:x for x in prev}
def one(i):
    n=i['n']; b=i['body'] or ''
    m=re.search(r'```(?:cpp|c\+\+)?\n(.*?)```', b, re.S)
    if not m: return dict(n=n,std='c++20',title=i['title'][:80],state='nocode',c9=None,e9='NOCODE')
    code=m.group(1)
    ms=re.search(r'-std=(c\+\+|gnu\+\+)(\d+)', b); std=('gnu++' if ms and ms.group(1).startswith('gnu') else 'c++')+(ms.group(2) if ms else '20')
    p=f'/tmp/rt0511/r/i{n}.cpp'; open(p,'w').write(code)
    x=f'/tmp/rt0511/r/x{n}'
    c=run([F,f'-std={std}','-O0',p,'-o',x])
    g=run([G,f'-std={std}','-O0','-x','c++',p,'-o',x+'.g']+CI,env={'LD_LIBRARY_PATH':'/mnt/sda1/gccdev/install/lib64'})
    c9=prevd.get(n,{}).get('c10')
    return dict(n=n,std=std,title=i['title'][:80],state='open',c9=c9,c10=c[0],cg=g[0],e9=c[1])
with ThreadPoolExecutor(max_workers=4) as ex:
    res=list(ex.map(one,issues))
json.dump(res,open(OUT,'w'),indent=0)
from collections import Counter
print('done',len(res),Counter((r['c9'],r['c10']) for r in res))
for r in res:
    if r['c9']!=r['c10']: print('CHANGE',r['n'],'0.5.10',r['c9'],'-> 0.5.11',r['c10'],'gcc',r['cg'],'|',r['title'][:70],'|',r['e9'][:110])
