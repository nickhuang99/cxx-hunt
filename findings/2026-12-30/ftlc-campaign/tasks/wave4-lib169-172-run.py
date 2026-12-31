#!/usr/bin/env python3
"""wave-4 seg 3/3 (lib-169..lib-172) three-way re-run of the not_run rows.

ftlc 0.5.9 official / gcc 16.2.0 / clang 22.1.8 (gcc16 libstdc++ headers), -std=c++11 -O0.
Reads existing tasks/<batch>/<slug>/case.cpp + batch-result.tsv (feature/paper columns) +
pages.tsv (page column), re-runs the three compilers, writes
<slug>/{cmd.txt,result.txt,verdict.md} and refreshes batch-result.tsv (9 cols x 20 rows).
Usage: python3 run_lib169_172.py <batch-dir> [--jobs N] [fid ...]
"""
import os, sys, subprocess, hashlib, tempfile, shutil
from concurrent.futures import ThreadPoolExecutor

FTLC = '/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux'
GCC = '/mnt/sda1/gccdev/install/bin/g++'
CLANG = '/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++'
C16 = '/mnt/sda1/gccdev/install/include/c++/16.2.0'
LIBC = '/mnt/sda1/gccdev/install/lib64'
MIRROR = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
UNSUP = ('does not support', 'not supported', 'unsupported', 'file not found')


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
    for attempt in range(3):
        try:
            with open(errf, 'w') as ef:
                p = subprocess.run(cmd, stderr=ef, stdout=subprocess.DEVNULL, env=env, timeout=120)
            res['cc'] = p.returncode
        except Exception as ex:
            res['cc'] = 124 if 'Timeout' in type(ex).__name__ else 99
            res['err'] = 'SPAWN/TIMEOUT: %s' % ex
        if res['cc'] not in (124, 99):
            break
    if not res['err']:
        try:
            res['err'] = open(errf, errors='replace').read().strip()
        except Exception:
            pass
    if res['cc'] == 0 and os.path.exists(binary):
        rd = os.path.join(rundir, cc)
        shutil.rmtree(rd, ignore_errors=True)
        os.makedirs(rd, exist_ok=True)
        for r_attempt in range(2):
            try:
                rp = subprocess.run([binary], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                                    timeout=30, env=env, cwd=rd)
                o = rp.stdout
                res['run_rc'] = rp.returncode
                res['md5'] = hashlib.md5(o).hexdigest()
                res['out'] = o.decode('utf-8', 'replace')
                break
            except subprocess.TimeoutExpired:
                res['run_rc'] = 'TIMEOUT'
    return res


def firsterr(err, n=200):
    for l in err.splitlines():
        if 'error' in l.lower():
            return l.strip()[:n]
    ls = err.strip().splitlines()
    return ls[0][:n] if ls else ''


def main():
    batchdir = os.path.abspath(sys.argv[1].rstrip('/'))
    args = sys.argv[2:]
    jobs = 8
    if '--jobs' in args:
        i = args.index('--jobs'); jobs = int(args[i + 1]); args = args[:i] + args[i + 2:]
    only = set(args) or None
    rows0 = [l.rstrip('\n').split('\t') for l in open(os.path.join(batchdir, 'batch-result.tsv')) if l.strip()]
    pages = [l.rstrip('\n').split('\t') for l in open(os.path.join(batchdir, 'pages.tsv')) if l.strip()]
    assert len(rows0) == 20 and len(pages) == 20, (batchdir, len(rows0), len(pages))
    std = 'c++' + pages[0][0].replace('C++', '')
    sandbox = tempfile.mkdtemp(prefix='ftlc-w4-', dir='/tmp')
    for sub in ('home', 'tmp'):
        os.makedirs(os.path.join(sandbox, sub), exist_ok=True)

    jobs_l = []
    for i, (row, pg) in enumerate(zip(rows0, pages), 1):
        fid, feature, paper = row[0], row[1], row[2]
        page = pg[1].replace(' ', '_')
        note = row[8]
        d = os.path.join(batchdir, fid)
        src = os.path.join(d, 'case.cpp')
        if not os.path.exists(src):
            print('MISSING', src); sys.exit(1)
        jobs_l.append((i, fid, feature, paper, page, note, d, src))

    def work(j):
        i, fid, feature, paper, page, note, d, src = j
        if only and fid not in only:
            return j, None
        r = {}
        for cc in ('gcc', 'clang', 'ftlc'):
            r[cc] = compile_run(cc, os.path.join(sandbox, '%s_%s.out' % (i, cc)), src, std,
                                sandbox, '%s_%s' % (i, cc), os.path.join(sandbox, 'run_%02d' % i))
        return j, r

    results = {}
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for j, r in ex.map(work, jobs_l):
            if r is not None:
                results[j[0]] = (j, r)

    envline = subprocess.run([FTLC, '--version'], stdout=subprocess.PIPE).stdout.decode().strip()
    gccv = subprocess.run([GCC, '--version'], stdout=subprocess.PIPE).stdout.decode().splitlines()[0].strip()
    clv = subprocess.run([CLANG, '--version'], stdout=subprocess.PIPE).stdout.decode().splitlines()[0].strip()

    tsv_lines = []
    for i, (row, pg) in enumerate(zip(rows0, pages), 1):
        j = [x for x in jobs_l if x[0] == i][0]
        if i not in results:
            tsv_lines.append('\t'.join(row)); continue
        _, fid, feature, paper, page, note, d, src = j
        r = results[i][1]
        g, c, f = r['gcc'], r['clang'], r['ftlc']
        same_out = (g['md5'] is not None and g['md5'] == c['md5'] == f['md5']
                    and g['run_rc'] == c['run_rc'] == f['run_rc'])
        if g['cc'] == 0 and c['cc'] == 0 and f['cc'] == 0:
            verdict = '支持' if same_out else 'DIFF'
        elif g['cc'] != 0 and c['cc'] != 0 and f['cc'] != 0:
            verdict = '拒绝'
        elif g['cc'] == 0 and c['cc'] == 0 and f['cc'] != 0:
            verdict = 'ftlc-unsupported' if any(m in f['err'].lower() for m in UNSUP) else 'DIFF'
        else:
            verdict = 'DIFF'
        run_same = 'true' if same_out else ('n/a' if (g['cc'] != 0 or c['cc'] != 0 or f['cc'] != 0) else 'false')
        lines = ['# %02d-%s — %s (%s)' % (i, fid.split('-', 1)[1], feature, paper),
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
        cmd = ['# %s — %s (%s)' % (fid, feature, paper),
               '# 三方实测（-std=%s -O0），case.cpp 见本目录' % std,
               'W=%s' % d,
               'S=$(mktemp -d /tmp/ftlc-worker-XXXXXX); mkdir -p $S/home $S/tmp',
               'export HOME=$S/home TMPDIR=$S/tmp LD_LIBRARY_PATH=%s' % LIBC,
               'FTLC_NOCACHE=1 %s -std=%s -O0 $W/case.cpp -o $S/ftlc.out' % (FTLC, std),
               '%s -std=%s -O0 $W/case.cpp -o $S/gcc.out -lm' % (GCC, std),
               '%s -std=%s -O0 \\' % (CLANG, std),
               '  -nostdinc++ -isystem %s -isystem %s/x86_64-pc-linux-gnu $W/case.cpp -o $S/clang.out \\' % (C16, C16),
               '  -L%s -lstdc++ -lm' % LIBC,
               '$S/ftlc.out; $S/gcc.out; $S/clang.out']
        open(os.path.join(d, 'cmd.txt'), 'w').write('\n'.join(cmd) + '\n')
        v = ['# %s — %s' % (fid, feature), '',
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
        if verdict == 'DIFF':
            v.append('- **DIFF 证据**: `repro_min.cpp` / `dedup-search.txt` / `issue-draft.md`（同目录）')
        v.append('- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`')
        v.append('- **备注**: %s' % note)
        v.append('- **环境**: %s / %s / %s ; 沙盒 %s' % (envline, gccv, clv, sandbox))
        open(os.path.join(d, 'verdict.md'), 'w').write('\n'.join(v) + '\n')
        tsv_lines.append('\t'.join([fid, feature, paper, str(g['cc']), str(c['cc']),
                                    str(f['cc']), run_same, verdict, note.replace('\t', ' ').replace('\n', ' ')]))
    if not only:
        open(os.path.join(batchdir, 'batch-result.tsv'), 'w').write('\n'.join(tsv_lines) + '\n')
    from collections import Counter
    print(os.path.basename(batchdir), std, dict(Counter(l.split('\t')[7] for l in tsv_lines)), 'sandbox=' + sandbox, flush=True)


if __name__ == '__main__':
    main()
