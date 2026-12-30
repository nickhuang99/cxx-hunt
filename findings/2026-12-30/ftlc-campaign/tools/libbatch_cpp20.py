#!/usr/bin/env python3
"""libbatch.py — 库成员页 batch 三方实测驱动（lib-0xx）.

用法:
  libbatch.py write <batchdir>     从 <batchdir>/gen_cases.py 生成 20 个 slug/case.cpp
  libbatch.py run   <batchdir>     三方编译+运行（并行），写 result.txt / cmd.txt / verdict.md / batch-result.tsv
  libbatch.py all   <batchdir>
gen_cases.py 暴露 STD 与 CASES = [ (slug, feature, paper, note, code), ... ] (20 项)
"""
import os, sys, subprocess, hashlib, json, shutil, tempfile
from concurrent.futures import ThreadPoolExecutor

FTLC = '/mnt/sda2/clangdev/ftlc/bin/ftlc'
GCC = '/mnt/sda1/gccdev/install/bin/g++'
CLANG = '/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23'
C16 = '/mnt/sda1/gccdev/install/include/c++/16.2.0'
LIBC = '/mnt/sda1/gccdev/install/lib64'
MIRROR = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'

def load_spec(batchdir):
    import importlib.util
    p = os.path.join(batchdir, 'gen_cases.py')
    spec = importlib.util.spec_from_file_location('gen_cases', p)
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m.STD, m.CASES

def write_cases(batchdir):
    std, cases = load_spec(batchdir)
    assert len(cases) == 20, len(cases)
    for i, (slug, feature, paper, note, code) in enumerate(cases, 1):
        d = os.path.join(batchdir, '%02d-%s' % (i, slug))
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, 'case.cpp'), 'w') as f:
            code = code.replace('%%', '%').replace('%(P)s', MIRROR)
            f.write(code if code.endswith('\n') else code + '\n')
    print('wrote %d cases to %s' % (len(cases), batchdir))

def compile_run(cc, binary, outs, src, std, sandbox, tag):
    """returns dict(cc, run_rc, md5, out, err)"""
    errf = os.path.join(sandbox, tag + '.err')
    env = dict(os.environ)
    env['HOME'] = os.path.join(sandbox, 'home'); env['TMPDIR'] = os.path.join(sandbox, 'tmp')
    if cc == 'ftlc':
        cmd = [FTLC, '-std=' + std, '-O0', src, '-o', binary]
        env['FTLC_NOCACHE'] = '1'
    elif cc == 'gcc':
        cmd = [GCC, '-std=' + std, '-O0', src, '-o', binary, '-lm']
        env['LD_LIBRARY_PATH'] = LIBC
    else:
        cmd = [CLANG, '-std=' + std, '-O0', '-nostdinc++', '-isystem', C16, '-isystem', C16 + '/x86_64-pc-linux-gnu',
               src, '-o', binary, '-L' + LIBC, '-lstdc++', '-lm']
        env['LD_LIBRARY_PATH'] = LIBC
    with open(errf, 'w') as ef:
        p = subprocess.run(cmd, stderr=ef, stdout=subprocess.DEVNULL, env=env)
    rc = p.returncode
    res = {'cc': rc, 'run_rc': None, 'md5': None, 'out': '', 'err': ''}
    try:
        res['err'] = open(errf, errors='replace').read().strip()
    except Exception: pass
    if rc == 0 and os.path.exists(binary):
        try:
            rp = subprocess.run([binary], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, timeout=20,
                                env=env)
            o = rp.stdout
            res['run_rc'] = rp.returncode
            res['md5'] = hashlib.md5(o).hexdigest()
            res['out'] = o.decode('utf-8', 'replace')
        except subprocess.TimeoutExpired:
            res['run_rc'] = 'TIMEOUT'
    return res

def firsterr(err, n=160):
    for l in err.splitlines():
        if 'error' in l:
            return l[:n]
    ls = err.splitlines()
    return (ls[0][:n] if ls else '')

def run_batch(batchdir):
    std_ver, cases = load_spec(batchdir)
    std = '-' + std_ver.lower() if False else 'c++' + std_ver.replace('C++', '').replace('c++', '')
    sandbox = tempfile.mkdtemp(prefix='ftlc-worker-', dir='/tmp')
    for sub in ('home', 'tmp'): os.makedirs(os.path.join(sandbox, sub), exist_ok=True)
    jobs = []
    for i, (slug, feature, paper, note, code) in enumerate(cases, 1):
        d = os.path.join(batchdir, '%02d-%s' % (i, slug))
        src = os.path.join(d, 'case.cpp')
        if not os.path.exists(src):
            print('MISSING', src); sys.exit(1)
        jobs.append((i, slug, feature, paper, note, d, src))
    def work(j):
        i, slug, feature, paper, note, d, src = j
        r = {}
        for cc in ('gcc', 'clang', 'ftlc'):
            r[cc] = compile_run(cc, os.path.join(sandbox, '%s_%s.out' % (i, cc)), None, src, std, sandbox,
                                '%s_%s' % (i, cc))
        return j, r
    results = {}
    with ThreadPoolExecutor(max_workers=int(os.environ.get('LIBBATCH_JOBS','8'))) as ex:
        for j, r in ex.map(work, jobs):
            results[j[0]] = (j, r)
    envline = subprocess.run([FTLC, '--version'], stdout=subprocess.PIPE).stdout.decode().strip()
    gccv = subprocess.run([GCC, '--version'], stdout=subprocess.PIPE).stdout.decode().splitlines()[0].strip()
    clv = subprocess.run([CLANG, '--version'], stdout=subprocess.PIPE).stdout.decode().splitlines()[0].strip()
    uname = subprocess.run(['uname', '-sr'], stdout=subprocess.PIPE).stdout.decode().strip()
    tsv_lines = []
    for i in sorted(results):
        j, r = results[i]
        _, slug, feature, paper, note, d, src = j
        g, c, f = r['gcc'], r['clang'], r['ftlc']
        same_out = (g['md5'] is not None and g['md5'] == c['md5'] == f['md5'] and g['run_rc'] == c['run_rc'] == f['run_rc'])
        if g['cc'] == 0 and c['cc'] == 0 and f['cc'] == 0:
            verdict = '支持' if same_out else 'DIFF'
        elif g['cc'] != 0 and c['cc'] != 0 and f['cc'] != 0:
            verdict = '拒绝'
        elif g['cc'] == 0 and c['cc'] == 0 and f['cc'] != 0:
            low = f['err'].lower()
            verdict = 'ftlc-unsupported' if any(m in low for m in ('does not support', 'not supported', 'unsupported', 'file not found')) else 'DIFF'
        elif g['cc'] != 0 and c['cc'] != 0 and f['cc'] == 0:
            verdict = 'DIFF'
        else:
            verdict = 'DIFF'
        run_same = 'true' if same_out else ('n/a' if (g['cc'] != 0 or c['cc'] != 0 or f['cc'] != 0) else 'false')
        # result.txt
        lines = []
        lines.append('# %02d-%s — %s (%s)' % (i, slug, feature, paper))
        lines.append('# 三方实测：-std=%s -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ 头) / LD_LIBRARY_PATH=%s' % (std, LIBC))
        lines.append('cmd: see cmd.txt')
        lines.append('gcc_cc=%s clang_cc=%s ftlc_cc=%s' % (g['cc'], c['cc'], f['cc']))
        for nm, x in (('gcc', g), ('clang', c), ('ftlc', f)):
            if x['cc'] == 0 and x['md5']:
                lines.append('%s_run_rc=%s md5=%s out=%r' % (nm, x['run_rc'], x['md5'], x['out'][:400]))
            elif x['cc'] == 0:
                lines.append('%s_run_rc=%s (no binary)' % (nm, x['run_rc']))
            else:
                lines.append('%s_cc=%s err=%r' % (nm, x['cc'], firsterr(x['err'])))
        lines.append('run_same=%s' % run_same)
        lines.append('# verdict: %s' % verdict)
        lines.append('# note: %s' % note)
        lines.append('env: %s / %s / %s ; uname -sr: %s' % (envline, gccv, clv, uname))
        open(os.path.join(d, 'result.txt'), 'w').write('\n'.join(lines) + '\n')
        # cmd.txt
        W = d
        cmd = []
        cmd.append('# %02d-%s — %s (%s)' % (i, slug, feature, paper))
        cmd.append('# 三方实测（-std=%s -O0），case.cpp 见本目录' % std)
        cmd.append('W=%s' % W)
        cmd.append('S=$(mktemp -d /tmp/ftlc-worker-XXXXXX); mkdir -p $S/home $S/tmp')
        cmd.append('export HOME=$S/home TMPDIR=$S/tmp LD_LIBRARY_PATH=%s' % LIBC)
        cmd.append('FTLC_NOCACHE=1 %s -std=%s -O0 $W/case.cpp -o $S/ftlc.out' % (FTLC, std))
        cmd.append('%s -std=%s -O0 $W/case.cpp -o $S/gcc.out' % (GCC, std))
        cmd.append('%s -std=%s -O0 \\' % (CLANG, std))
        cmd.append('  -nostdinc++ -isystem %s -isystem %s/x86_64-pc-linux-gnu $W/case.cpp -o $S/clang.out \\' % (C16, C16))
        cmd.append('  -L%s -lstdc++' % LIBC)
        cmd.append('$S/ftlc.out; $S/gcc.out; $S/clang.out')
        open(os.path.join(d, 'cmd.txt'), 'w').write('\n'.join(cmd) + '\n')
        # verdict.md
        page = ' '.join(feature.split())  # placeholder
        v = []
        v.append('# %02d-%s — %s' % (i, slug, feature))
        v.append('')
        v.append('**判定：%s**' % verdict)
        v.append('')
        v.append('- **规范**：%s；cppreference 本地镜像：`%s`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`' % (paper, MIRROR))
        v.append('- **标准**：-std=%s -O0' % std)
        v.append('- **实测**：gcc cc=%s / clang cc=%s / ftlc cc=%s ; run_same=%s' % (g['cc'], c['cc'], f['cc'], run_same))
        if g['md5']:
            v.append('  - gcc run=%s md5=%s ; clang run=%s md5=%s ; ftlc run=%s md5=%s' % (g['run_rc'], g['md5'], c['run_rc'], c['md5'], f['run_rc'], f['md5']))
        if f['cc'] != 0:
            v.append('  - ftlc err: `%s`' % firsterr(f['err']).replace('`', "'"))
        if g['cc'] != 0:
            v.append('  - gcc err: `%s`' % firsterr(g['err']).replace('`', "'"))
        if c['cc'] != 0:
            v.append('  - clang err: `%s`' % firsterr(c['err']).replace('`', "'"))
        v.append('- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`')
        v.append('- **备注**：%s' % note)
        v.append('- **环境**：%s / %s / %s ; %s ; 沙盒 %s' % (envline, gccv, clv, uname, sandbox))
        open(os.path.join(d, 'verdict.md'), 'w').write('\n'.join(v) + '\n')
        tsv_lines.append('\t'.join(['%02d-%s' % (i, slug), feature, paper, str(g['cc']), str(c['cc']), str(f['cc']), run_same, verdict, note.replace('\t', ' ')]))
    open(os.path.join(batchdir, 'batch-result.tsv'), 'w').write('\n'.join(tsv_lines) + '\n')
    from collections import Counter
    print(os.path.basename(batchdir), std, dict(Counter(l.split('\t')[7] for l in tsv_lines)), 'sandbox=' + sandbox)

if __name__ == '__main__':
    mode, batchdir = sys.argv[1], sys.argv[2].rstrip('/')
    if mode in ('write', 'all'): write_cases(batchdir)
    if mode in ('run', 'all'): run_batch(batchdir)
