import json, csv, re, subprocess, os, sys
FTLC='/mnt/sda2/clangdev/ftlc-0.5.10/official/ftlc-x64-linux'
GCC='/mnt/sda1/gccdev/install/bin/g++'
GCCC='/mnt/sda1/gccdev/install/bin/gcc'
CLANG='/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++'
CLANGC='/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang'
INC16=['-isystem','/mnt/sda1/gccdev/install/include/c++/16.2.0','-isystem','/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu','-isystem','/mnt/sda1/gccdev/install/include/c++/16.2.0/backward']
rows=json.load(open('/tmp/recheck/raw-results.json'))
out=[]
for r in rows:
    n=r['number']; is_c = (r.get('lang')=='C')
    p=f"/tmp/recheck/src/{n}{'.c' if is_c else '.cpp'}"
    if not os.path.exists(p):
        out.append(dict(r, clang16=r['clang'], f2=r['ftlc'], g2=r['gcc'], note='nofile')); continue
    env=dict(os.environ, FTLC_NOCACHE='1')
    if is_c:
        fcmd=[FTLC,'-std=c23','-O0','-c',p,'-o',f'/tmp/recheck/src/{n}.o']
        gcmd=[GCCC,'-std=c23','-O0','-c',p,'-o',f'/tmp/recheck/src/{n}g.o']
        ccmd=[CLANGC,'-std=c23','-O0','-c',p,'-o',f'/tmp/recheck/src/{n}c.o']
    else:
        fcmd=[FTLC,'-std=c++23','-O0','-c',p,'-o',f'/tmp/recheck/src/{n}.o']
        gcmd=[GCC,'-std=c++23','-O0','-c',p,'-o',f'/tmp/recheck/src/{n}g.o']
        ccmd=[CLANG,'-std=c++23','-O0','-c',p,'-o',f'/tmp/recheck/src/{n}c.o']+INC16
    def run(cmd):
        try:
            x=subprocess.run(cmd, capture_output=True, text=True, timeout=120, env=env)
            return x.returncode, (x.stderr.split('\n')[0][:200] if x.stderr else ''), (x.stdout or '').strip()[:100]
        except subprocess.TimeoutExpired:
            return 'TIMEOUT','',''
    f,fe,_=run(fcmd); g,ge,_=run(gcmd); c,ce,_=run(ccmd)
    out.append(dict(r, ftlc23=f, gcc23=g, clang23=c, ftlc_err23=fe, gcc_err=ge, clang_err=ce))
    print(n, r['flag'], f, g, c, flush=True)
json.dump(out, open('/tmp/recheck/results2.json','w'))
print('DONE', len(out))
