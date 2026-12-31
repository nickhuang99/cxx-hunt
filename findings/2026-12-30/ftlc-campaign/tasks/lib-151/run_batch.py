#!/usr/bin/env python3
"""Three-way runner for FTLC wave-2 段 5/8 (lib-149..lib-160): C++11 member pages.

ftlc 0.5.9 official / gcc 16.2.0 / clang 22.1.8 (gcc16 libstdc++ headers), -std=c++11 -O0.
Reads <batchdir>/gen_cases.py (STD, MIRROR, CASES=[(slug, feature, paper, page, note, code)]),
writes <batchdir>/NN-<slug>/{case.cpp,cmd.txt,result.txt,verdict.md} and <batchdir>/batch-result.tsv.
"""
import os, sys, subprocess, hashlib, tempfile, shutil, importlib.util
from concurrent.futures import ThreadPoolExecutor

FTLC = '/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux'
GCC = '/mnt/sda1/gccdev/install/bin/g++'
CLANG = '/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++'
C16 = '/mnt/sda1/gccdev/install/include/c++/16.2.0'
LIBC = '/mnt/sda1/gccdev/install/lib64'
MIRROR = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'


def load_spec(batchdir):
    p = os.path.join(batchdir, 'gen_cases.py')
    spec = importlib.util.spec_from_file_location('gen_cases', p)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m.STD, m.CASES


def write_cases(batchdir):
    std, cases = load_spec(batchdir)
    assert len(cases) == 20, (batchdir, len(cases))
    for i, (slug, feature, paper, page, note, code) in enumerate(cases, 1):
        d = os.path.join(batchdir, '%02d-%s' % (i, slug))
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, 'case.cpp'), 'w') as f:
            f.write(code if code.endswith('\n') else code + '\n')
    print('wrote %d cases to %s' % (len(cases), batchdir), flush=True)


def compile_run(cc, binary, src, std, sandbox, tag, rundir):
    errf = os.path.join(sandbox, tag + '.err')
    env = dict(os.environ)
    env['HOME'] = os.path.join(sandbox, 'home')
    env['TMPDIR'] = os.path.join(sandbox, 'tmp')
    if cc == 'ftlc':
        cmd = [FTLC, '-std=' + std, '-O0', src, '-o', binary]
        env['FTLC_NOCACHE'] = '1'
    elif cc == 'gcc':
        cmd = [GCC, '-std=' + std, '-O0', src, '-o', binary, '-lm']
        env['LD_LIBRARY_PATH'] = LIBC
    else:
        cmd = [CLANG, '-std=' + std, '-O0', '-nostdinc++', '-isystem', C16,
               '-isystem', C16 + '/x86_64-pc-linux-gnu', '-isystem', C16 + '/backward',
               '-isystem', '/usr/include', '-isystem', '/usr/include/x86_64-linux-gnu',
               src, '-o', binary, '-L' + LIBC, '-lstdc++', '-lm']
        env['LD_LIBRARY_PATH'] = LIBC
    res = {'cc': None, 'run_rc': None, 'md5': None, 'out': '', 'err': '', 'cmd': ' '.join(cmd)}
    try:
        with open(errf, 'w') as ef:
            p = subprocess.run(cmd, stderr=ef, stdout=subprocess.DEVNULL, env=env, timeout=300)
        res['cc'] = p.returncode
    except Exception as ex:
        res['cc'] = 99
        res['err'] = 'SPAWN-ERROR: %s' % ex
    if not res['err']:
        try:
            res['err'] = open(errf, errors='replace').read().strip()
        except Exception:
            pass
    if res['cc'] == 0 and os.path.exists(binary):
        rd = os.path.join(rundir, cc)
        shutil.rmtree(rd, ignore_errors=True)
        os.makedirs(rd, exist_ok=True)
        try:
            rp = subprocess.run([binary], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                                timeout=30, env=env, cwd=rd)
            o = rp.stdout
            res['run_rc'] = rp.returncode
            res['md5'] = hashlib.md5(o).hexdigest()
            res['out'] = o.decode('utf-8', 'replace')
        except subprocess.TimeoutExpired:
            res['run_rc'] = 'TIMEOUT'
    return res


def firsterr(err, n=200):
    for l in err.splitlines():
        if 'error' in l.lower():
            return l.strip()[:n]
    ls = err.strip().splitlines()
    return ls[0][:n] if ls else ''


def run_batch(batchdir):
    std_ver, cases = load_spec(batchdir)
    std = 'c++' + std_ver.replace('C++', '').replace('c++', '')
    sandbox = tempfile.mkdtemp(prefix='ftlc-worker-', dir='/tmp')
    for sub in ('home', 'tmp'):
        os.makedirs(os.path.join(sandbox, sub), exist_ok=True)
    jobs = []
    for i, (slug, feature, paper, page, note, code) in enumerate(cases, 1):
        d = os.path.join(batchdir, '%02d-%s' % (i, slug))
        src = os.path.join(d, 'case.cpp')
        if not os.path.exists(src):
            print('MISSING', src, flush=True)
            sys.exit(1)
        jobs.append((i, slug, feature, paper, page, note, d, src))

    def work(j):
        i, slug, feature, paper, page, note, d, src = j
        r = {}
        for cc in ('gcc', 'clang', 'ftlc'):
            r[cc] = compile_run(cc, os.path.join(sandbox, '%s_%s.out' % (i, cc)), src, std,
                                sandbox, '%s_%s' % (i, cc), os.path.join(sandbox, 'run_%02d' % i))
        return j, r

    results = {}
    with ThreadPoolExecutor(max_workers=int(os.environ.get('LIBBATCH_JOBS', '8'))) as ex:
        for j, r in ex.map(work, jobs):
            results[j[0]] = (j, r)
    envline = subprocess.run([FTLC, '--version'], stdout=subprocess.PIPE).stdout.decode().strip()
    gccv = subprocess.run([GCC, '--version'], stdout=subprocess.PIPE).stdout.decode().splitlines()[0].strip()
    clv = subprocess.run([CLANG, '--version'], stdout=subprocess.PIPE).stdout.decode().splitlines()[0].strip()
    tsv_lines = []
    for i in sorted(results):
        j, r = results[i]
        _, slug, feature, paper, page, note, d, src = j
        g, c, f = r['gcc'], r['clang'], r['ftlc']
        same_out = (g['md5'] is not None and g['md5'] == c['md5'] == f['md5']
                    and g['run_rc'] == c['run_rc'] == f['run_rc'])
        if g['cc'] == 0 and c['cc'] == 0 and f['cc'] == 0:
            verdict = '支持' if same_out else 'DIFF'
        elif g['cc'] != 0 and c['cc'] != 0 and f['cc'] != 0:
            verdict = '拒绝'
        elif g['cc'] == 0 and c['cc'] == 0 and f['cc'] != 0:
            low = f['err'].lower()
            verdict = 'ftlc-unsupported' if any(m in low for m in (
                'does not support', 'not supported', 'unsupported', 'file not found')) else 'DIFF'
        else:
            verdict = 'DIFF'
        run_same = 'true' if same_out else ('n/a' if (g['cc'] != 0 or c['cc'] != 0 or f['cc'] != 0) else 'false')
        lines = ['# %02d-%s — %s (%s)' % (i, slug, feature, paper),
                 '# 三方实测：-std=%s -O0；ftlc 0.5.9 official FTLC_NOCACHE=1 / gcc 16.2.0 / clang 22.1.8 (gcc16 libstdc++ 头) / LD_LIBRARY_PATH=%s' % (std, LIBC),
                 'cmd: see cmd.txt',
                 'gcc_cc=%s clang_cc=%s ftlc_cc=%s' % (g['cc'], c['cc'], f['cc'])]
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
        lines.append('env: %s / %s / %s' % (envline, gccv, clv))
        open(os.path.join(d, 'result.txt'), 'w').write('\n'.join(lines) + '\n')
        cmd = ['# %02d-%s — %s (%s)' % (i, slug, feature, paper),
               '# 三方实测（-std=%s -O0），case.cpp 见本目录' % std,
               'W=%s' % d,
               'S=$(mktemp -d /tmp/ftlc-worker-XXXXXX); mkdir -p $S/home $S/tmp',
               'export HOME=$S/home TMPDIR=$S/tmp LD_LIBRARY_PATH=%s' % LIBC,
               'FTLC_NOCACHE=1 %s -std=%s -O0 $W/case.cpp -o $S/ftlc.out' % (FTLC, std),
               '%s -std=%s -O0 $W/case.cpp -o $S/gcc.out' % (GCC, std),
               '%s -std=%s -O0 \\' % (CLANG, std),
               '  -nostdinc++ -isystem %s -isystem %s/x86_64-pc-linux-gnu $W/case.cpp -o $S/clang.out \\' % (C16, C16),
               '  -L%s -lstdc++ -lm' % LIBC,
               '$S/ftlc.out; $S/gcc.out; $S/clang.out']
        open(os.path.join(d, 'cmd.txt'), 'w').write('\n'.join(cmd) + '\n')
        v = ['# %02d-%s — %s' % (i, slug, feature), '',
             '- **Feature**: %s' % feature,
             '- **cppreference（本地镜像）**: `%s%s.html`' % (MIRROR, page),
             '- **规范**: %s' % paper,
             '- **flags**: -std=%s -O0（三方一律）' % std,
             '- **判定**: **%s**' % verdict,
             '- **实测**: gcc cc=%s / clang cc=%s / ftlc cc=%s ; run_same=%s' % (g['cc'], c['cc'], f['cc'], run_same)]
        if g['md5'] is not None:
            v.append('  - gcc run=%s md5=%s ; clang run=%s md5=%s ; ftlc run=%s md5=%s' % (
                g['run_rc'], g['md5'], c['run_rc'], c['md5'], f['run_rc'], f['md5']))
        if g['cc'] == 0:
            v.append('  - gcc out: `%r`' % g['out'][:200])
        for nm, x in (('gcc', g), ('clang', c), ('ftlc', f)):
            if x['cc'] != 0:
                v.append('  - %s err: `%s`' % (nm, firsterr(x['err']).replace('`', "'")))
        v.append('- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`')
        v.append('- **备注**: %s' % note)
        v.append('- **环境**: %s / %s / %s ; 沙盒 %s' % (envline, gccv, clv, sandbox))
        open(os.path.join(d, 'verdict.md'), 'w').write('\n'.join(v) + '\n')
        tsv_lines.append('\t'.join(['%02d-%s' % (i, slug), feature, paper, str(g['cc']), str(c['cc']),
                                    str(f['cc']), run_same, verdict, note.replace('\t', ' ').replace('\n', ' ')]))
    open(os.path.join(batchdir, 'batch-result.tsv'), 'w').write('\n'.join(tsv_lines) + '\n')
    from collections import Counter
    print(os.path.basename(batchdir), std, dict(Counter(l.split('\t')[7] for l in tsv_lines)), 'sandbox=' + sandbox, flush=True)


if __name__ == '__main__':
    mode, batchdir = sys.argv[1], sys.argv[2].rstrip('/')
    if mode in ('write', 'all'):
        write_cases(batchdir)
    if mode in ('run', 'all'):
        run_batch(batchdir)
