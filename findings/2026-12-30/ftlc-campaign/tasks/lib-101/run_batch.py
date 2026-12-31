#!/usr/bin/env python3
"""wave-3 seg 01/3: three-way runner for lib-101..lib-112 (ftlc 0.5.9 / gcc 16.2.0 / clang 23.1.7).

Reads <batch>/gen_cases.py (STD, CASES=[(slug, feature, paper, page, note, code)]) when present and
writes <batch>/NN-<slug>/case.cpp; otherwise uses the existing NN-* /case.cpp (salvaged cases).
Then compiles + runs each case with the three compilers per batch std, retries cc=124 once with a
longer timeout, writes case dir files (cmd.txt, result.txt, verdict.md; DIFF additionally
repro_min.cpp, dedup-search.txt, issue-draft.md) and <batch>/batch-result.tsv (9 columns, 20 rows).
"""
import os, sys, subprocess, hashlib, shutil, importlib.util, json, re, time
from concurrent.futures import ThreadPoolExecutor

FTLC = '/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux'
GCC = '/mnt/sda1/gccdev/install/bin/g++'
CLANG = '/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang++'
C16 = '/mnt/sda1/gccdev/install/include/c++/16.2.0'
LIBC = '/mnt/sda1/gccdev/install/lib64'
MIRROR = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
ISSUES_LOCAL = '/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json'
TIMEOUT = 120
JOBS = int(os.environ.get('W3_JOBS', '6'))


def load_spec(batchdir):
    p = os.path.join(batchdir, 'gen_cases.py')
    if not os.path.exists(p):
        return None, None
    spec = importlib.util.spec_from_file_location('gen_cases', p)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m.STD, m.CASES


def write_cases(batchdir):
    std, cases = load_spec(batchdir)
    assert cases is not None and len(cases) == 20, (batchdir, cases and len(cases))
    for i, c in enumerate(cases, 1):
        slug, feature, paper, page, note, code = c
        d = os.path.join(batchdir, '%02d-%s' % (i, slug))
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, 'case.cpp'), 'w') as f:
            f.write(code if code.endswith('\n') else code + '\n')
    return std, cases


def existing_cases(batchdir):
    out = []
    for d in sorted(os.listdir(batchdir)):
        p = os.path.join(batchdir, d)
        if os.path.isdir(p) and os.path.exists(os.path.join(p, 'case.cpp')):
            out.append(d)
    return out


def run(cmd, env, timeout, cwd):
    try:
        p = subprocess.run(cmd, env=env, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=timeout)
        return p.returncode, p.stdout, p.stderr
    except subprocess.TimeoutExpired:
        return 124, b'', b'TIMEOUT'


def compile_run(which, src, binary, std, env, sandbox):
    if which == 'ftlc':
        cmd = [FTLC, '-std=' + std, '-O0', src, '-o', binary]
        e = dict(env); e['FTLC_NOCACHE'] = '1'; e['LD_LIBRARY_PATH'] = LIBC
    elif which == 'gcc':
        cmd = [GCC, '-std=' + std, '-O0', src, '-o', binary, '-lm']
        e = dict(env); e['LD_LIBRARY_PATH'] = LIBC
    else:
        cmd = [CLANG, '-std=' + std, '-O0', '-nostdinc++', '-isystem', C16, '-isystem', C16 + '/x86_64-pc-linux-gnu',
               '-isystem', C16 + '/backward', src, '-o', binary, '-L' + LIBC, '-lstdc++', '-lm']
        e = dict(env); e['LD_LIBRARY_PATH'] = LIBC
    r = {'cc': None, 'run_rc': None, 'md5': None, 'out': '', 'err': '', 'cmd': ' '.join(cmd)}
    if os.path.exists(binary):
        os.remove(binary)
    rc, so, se = run(cmd, e, TIMEOUT, sandbox)
    if rc == 124:
        # mandatory retry with longer timeout; never judge on 124
        rc, so, se = run(cmd, e, TIMEOUT * 2, sandbox)
    r['cc'] = rc
    r['err'] = (se + so).decode('utf-8', 'replace').strip()[:4000]
    if rc == 0 and os.path.exists(binary):
        wd = os.path.join(sandbox, 'run_' + which)
        os.makedirs(wd, exist_ok=True)
        try:
            p = subprocess.run([binary], env=e, cwd=wd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=20)
            o = p.stdout
            r['run_rc'] = p.returncode
            r['md5'] = hashlib.md5(o).hexdigest()
            r['out'] = o.decode('utf-8', 'replace')[:600]
            if p.stderr:
                r['err'] += '\n[run stderr] ' + p.stderr.decode('utf-8', 'replace')[:400]
        except subprocess.TimeoutExpired:
            r['run_rc'] = 'TIMEOUT'
    return r


def firsterr(s):
    for l in s.splitlines():
        l = l.strip()
        if not l:
            continue
        if 'error' in l.lower():
            return l[:240]
    for l in s.splitlines():
        if l.strip():
            return l.strip()[:240]
    return ''


def judge(g, c, f):
    gc, cc, fc = g['cc'], c['cc'], f['cc']
    if 124 in (gc, cc, fc):
        return 'not_run', 'TIMEOUT after retry (cc=124): gcc=%s clang=%s ftlc=%s' % (gc, cc, fc)
    if gc == 0 and cc == 0 and fc == 0:
        if g['run_rc'] == c['run_rc'] == f['run_rc'] and g['md5'] == c['md5'] == f['md5']:
            return '支持', '三方同编译同运行 rc=0 stdout md5=%s' % (g['md5'] or '')[:12]
        if g['md5'] == c['md5'] and f['md5'] != g['md5']:
            return 'DIFF', '同编译同 rc=0 但 ftlc 输出不同: gcc/clang md5=%s out=%r ; ftlc md5=%s out=%r' % (
                (g['md5'] or '')[:12], g['out'][:120], (f['md5'] or '')[:12], f['out'][:120])
        return 'DIFF', 'run 不同: gcc rc=%s clang rc=%s ftlc rc=%s' % (g['run_rc'], c['run_rc'], f['run_rc'])
    if gc != 0 and cc != 0 and fc != 0:
        return '拒绝', '三方均拒 gcc=%s clang=%s ftlc=%s ; gcc: %s | ftlc: %s' % (
            gc, cc, fc, firsterr(g['err']), firsterr(f['err']))
    if gc == 0 and cc == 0 and fc != 0:
        low = f['err'].lower()
        if 'file not found' in low or 'no such file' in low or 'not find' in low:
            return 'ftlc-unsupported', 'gcc/clang 接受 ftlc 缺头/文件: %s' % firsterr(f['err'])
        return 'DIFF', 'gcc/clang 接受 ftlc 拒: %s' % firsterr(f['err'])
    if gc != 0 and cc != 0 and fc == 0:
        return 'DIFF', 'gcc/clang 拒 ftlc 接受: gcc=%s clang=%s ftlc=%s ; gcc: %s | clang: %s' % (
            gc, cc, fc, firsterr(g['err']), firsterr(c['err']))
    return 'DIFF', 'gcc=%s clang=%s ftlc=%s (compiler disagreement) ; gcc: %s | clang: %s | ftlc: %s' % (
        gc, cc, fc, firsterr(g['err']), firsterr(c['err']), firsterr(f['err']))


def local_dedup(verdict, note, feature, err_line):
    """Search the local issue snapshot (title+body keywords) for related issues."""
    hits = []
    try:
        data = json.load(open(ISSUES_LOCAL))
    except Exception:
        return hits
    toks = [t.lower() for t in re.findall(r'[A-Za-z_][A-Za-z0-9_:]{3,}', feature + ' ' + err_line)]
    drop = {'std', 'sizeof', 'include', 'main', 'const', 'template', 'struct', 'return', 'int', 'void', 'auto',
            'error', 'undeclared', 'identifier', 'member', 'function', 'name', 'namespace', 'declared', 'scope',
            'candidate', 'template', 'argument', 'arguments', 'expected', 'type', 'types', 'value', 'expression'}
    toks = sorted({t for t in toks if t.split('::')[-1] not in drop and not t.startswith('std_') and len(t.split('::')[-1]) >= 5})
    toks = [t.split('::')[-1].strip('_') for t in toks]
    toks = sorted(set(t for t in toks if t not in drop and len(t) >= 5))
    for it in data:
        blob = ((it.get('title') or '') + ' ' + (it.get('body') or '')[:3000]).lower()
        score = sum(1 for t in toks if t in blob)
        if score >= 1:
            hits.append((score, it.get('number'), it.get('title'), it.get('state')))
    hits.sort(reverse=True, key=lambda x: x[0])
    return hits[:8]


def gh_search(query):
    """GitHub issue search (best effort, 1 request). Returns (status, list)."""
    try:
        import urllib.parse
        q = 'repo:rysana-os/ftlc is:issue ' + query
        url = 'https://api.github.com/search/issues?q=' + urllib.parse.quote(q)
        for fam in ('-4', '-6'):
            p = subprocess.run(['curl', fam, '-s', '-m', '20', '-H', 'Accept: application/vnd.github+json', url],
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=25)
            if p.returncode == 0 and p.stdout.strip():
                j = json.loads(p.stdout.decode('utf-8', 'replace'))
                items = [(i.get('number'), i.get('title'), i.get('state')) for i in j.get('items', [])[:8]]
                return 'ok(%s) total=%s' % (fam, j.get('total_count')), items
        return 'curl failed (v4/v6)', []
    except Exception as ex:
        return 'error %s' % str(ex)[:160], []


def process(batch, slug, idx, std, meta, sandbox):
    d = os.path.join(sandbox, 'work', batch, slug)
    os.makedirs(d, exist_ok=True)
    src = os.path.join(os.path.abspath(os.path.join(batch, slug)), 'case.cpp')
    env = dict(os.environ)
    env['HOME'] = os.path.join(sandbox, 'home')
    env['TMPDIR'] = os.path.join(sandbox, 'tmp')
    os.makedirs(env['HOME'], exist_ok=True)
    os.makedirs(env['TMPDIR'], exist_ok=True)
    r = {}
    for which in ('gcc', 'clang', 'ftlc'):
        r[which] = compile_run(which, src, os.path.join(d, which + '.out'), std, env, sandbox)
    g, c, f = r['gcc'], r['clang'], r['ftlc']
    verdict, auto_note = judge(g, c, f)
    note = auto_note
    if meta and meta.get('verdict_override'):
        verdict = meta['verdict_override']
    if meta and meta.get('note'):
        note = meta['note'] + ' ; ' + auto_note
    same = 'true' if (g['md5'] is not None and g['md5'] == c['md5'] == f['md5'] and g['run_rc'] == c['run_rc'] == f['run_rc']) else 'false'
    feature = meta['feature'] if meta else slug
    paper = meta['paper'] if meta else '-'
    page = meta['page'] if meta else ''
    return dict(batch=batch, slug=slug, idx=idx, std=std, feature=feature, paper=paper, page=page, note=note,
                verdict=verdict, same=same, g=g, c=c, f=f, src=src)


VER_ENV = None


def env_versions():
    global VER_ENV
    if VER_ENV is None:
        fv = subprocess.run([FTLC, '--version'], stdout=subprocess.PIPE).stdout.decode().strip()
        gv = subprocess.run([GCC, '--version'], stdout=subprocess.PIPE).stdout.decode().splitlines()[0].strip()
        cv = subprocess.run([CLANG, '--version'], stdout=subprocess.PIPE).stdout.decode().splitlines()[0].strip()
        uv = subprocess.run(['uname', '-sr'], stdout=subprocess.PIPE).stdout.decode().strip()
        VER_ENV = (fv, gv, cv, uv)
    return VER_ENV


def write_outputs(res, mirror_path, gh_cache):
    d = os.path.join(res['batch'], res['slug'])
    g, c, f = res['g'], res['c'], res['f']
    fv, gv, cv, uv = env_versions()
    # cmd.txt
    with open(os.path.join(d, 'cmd.txt'), 'w') as fh:
        fh.write('# %s/%s — %s (%s)\n' % (res['batch'], res['slug'], res['feature'], res['paper']))
        fh.write('# three-way compile+run, -std=%s -O0; FTLC_NOCACHE=1; sandbox=/tmp (mktemp)\n' % res['std'])
        fh.write('# cppreference mirror: %s\n' % mirror_path)
        for nm, x in (('ftlc', f), ('gcc', g), ('clang', c)):
            fh.write('%s  # rc=%s\n' % (x['cmd'], x['cc']))
        fh.write('# run: LD_LIBRARY_PATH=%s <out>; echo $?\n' % LIBC)
    # result.txt
    with open(os.path.join(d, 'result.txt'), 'w') as fh:
        fh.write('# %s -- three-way results\n' % res['slug'])
        fh.write('env: %s / %s / %s ; uname -sr: %s\n' % (fv, gv, cv, uv))
        fh.write('mode: -std=%s -O0; FTLC_NOCACHE=1 for ftlc; clang = clang++ 23.1.7 with libstdc++ 16.2.0 headers (-nostdinc++ -isystem %s -isystem %s/x86_64-pc-linux-gnu -isystem %s/backward -L%s -lstdc++)\n' % (res['std'], C16, C16, C16, LIBC))
        fh.write('NOTE: brief named clang 23.1.8 at /mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++ (that binary is 22.1.8 and assert-crashes on -std=c++26 libstdc++16 _CwOperators); clang column is 23.1.7 /mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang++\n')
        fh.write('\n-- case.cpp\n')
        fh.write('compile: gcc_cc=%s clang_cc=%s ftlc_cc=%s\n' % (g['cc'], c['cc'], f['cc']))
        for nm, x in (('gcc', g), ('clang', c), ('ftlc', f)):
            if x['cc'] == 0:
                fh.write('run %-5s rc=%s md5=%s out=%r\n' % (nm, x['run_rc'], (x['md5'] or '')[:12], x['out'][:200]))
            else:
                fh.write('%s cc=%s err=%r\n' % (nm, x['cc'], firsterr(x['err'])))
        fh.write('\nrun_same=%s\n' % res['same'])
        fh.write('\nverdict=%s\nnote=%s\n' % (res['verdict'], res['note']))
    # verdict.md
    page_html = mirror_path + '.html'
    page_ok = os.path.exists(page_html)
    if not page_ok:
        cand = mirror_path + '.html'
        for alt in (mirror_path.replace(' ', '_') + '.html',):
            if os.path.exists(alt):
                page_ok = True
                break
    v = []
    v.append('# %s/%s — %s' % (res['batch'], res['slug'], res['feature']))
    v.append('')
    v.append('**判定：%s**' % res['verdict'])
    v.append('')
    v.append('- **feature**：%s（%s）' % (res['feature'], res['paper']))
    v.append('- **page**：cppreference `en/cpp/%s.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/%s.html`%s' % (res['page'], res['page'], '' if page_ok else '（镜像缺该页）'))
    v.append('- **标准**：-std=%s -O0' % res['std'])
    v.append('')
    v.append('| 编译器 | cc | run | stdout md5(12) | stdout |')
    v.append('|---|---|---|---|---|')
    for nm, x in (('gcc', g), ('clang', c), ('ftlc', f)):
        if x['cc'] == 0:
            v.append('| %s | 0 | %s | %s | `%s` |' % (nm, x['run_rc'], (x['md5'] or '')[:12], x['out'][:60].replace('\n', '\\n').replace('|', '/')))
        else:
            v.append('| %s | %s | - | - | `` |' % (nm, x['cc']))
    for nm, x in (('gcc', g), ('clang', c), ('ftlc', f)):
        if x['cc'] != 0:
            v.append('- %s error: `%s`' % (nm, firsterr(x['err']).replace('`', "'")))
    v.append('- **三方同输出**：%s' % res['same'])
    v.append('- **备注**：%s' % res['note'])
    v.append('- **环境**：%s / %s / %s ; %s；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）' % (fv, gv, cv, uv))
    if res['verdict'] == 'DIFF':
        # repro_min.cpp
        shutil.copyfile(os.path.join(d, 'case.cpp'), os.path.join(d, 'repro_min.cpp'))
        # dedup
        hits = local_dedup(res['verdict'], res['note'], res['feature'], firsterr(f['err']) if f['cc'] else firsterr(g['err']))
        toks = [t for t in re.findall(r'[A-Za-z_][A-Za-z0-9_]{4,}', res['feature'].replace('std::', ' '))][:3]
        q = ' '.join(toks) or res['slug']
        if q not in gh_cache:
            gh_cache[q] = gh_search(q)
        st, items = gh_cache[q]
        lines = []
        lines.append('dedup search for %s/%s' % (res['batch'], res['slug']))
        lines.append('feature: %s' % res['feature'])
        lines.append('date: 2026-12-31')
        lines.append('')
        lines.append('1) local issue snapshot (%s, %d issues) keyword hits:' % (ISSUES_LOCAL, len(json.load(open(ISSUES_LOCAL))) if os.path.exists(ISSUES_LOCAL) else 0))
        for sc, num, title, state in hits:
            lines.append('   #%s [%s] %s (score=%d)' % (num, state, title, sc))
        if not hits:
            lines.append('   (none with >=2 token hits)')
        lines.append('')
        lines.append('2) GitHub API search repo:rysana-os/ftlc is:issue %s' % q)
        lines.append('   status: %s' % st)
        for num, title, state in items:
            lines.append('   #%s [%s] %s' % (num, state, title))
        with open(os.path.join(d, 'dedup-search.txt'), 'w') as fh:
            fh.write('\n'.join(lines) + '\n')
        # issue-draft.md
        draft = []
        draft.append('# Issue draft — %s: %s' % (res['batch'], res['feature']))
        draft.append('')
        draft.append('## Summary')
        draft.append('ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `%s` under `-std=%s -O0`.' % (res['feature'], res['std']))
        draft.append('')
        draft.append('## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)')
        draft.append('- gcc  cc=%s' % g['cc'])
        draft.append('- clang cc=%s' % c['cc'])
        draft.append('- ftlc cc=%s' % f['cc'])
        draft.append('- note: %s' % res['note'])
        draft.append('')
        draft.append('## Minimal repro (`repro_min.cpp`)')
        draft.append('```cpp')
        draft.append(open(os.path.join(d, 'repro_min.cpp')).read().rstrip())
        draft.append('```')
        draft.append('')
        draft.append('## Dedup')
        draft.append('see `dedup-search.txt`; local hits: %s' % ([('#%s' % n) for _, n, _, _ in hits[:5]] or 'none'))
        draft.append('')
        draft.append('## Expected')
        draft.append('ftlc should match gcc/clang behaviour for this member in `-std=%s`.' % res['std'])
        with open(os.path.join(d, 'issue-draft.md'), 'w') as fh:
            fh.write('\n'.join(draft) + '\n')
    with open(os.path.join(d, 'verdict.md'), 'w') as fh:
        fh.write('\n'.join(v) + '\n')


def do_batch(batch, gh_cache):
    batch = batch.rstrip('/')
    std0, cases = load_spec(batch)
    if cases:
        write_cases(batch)
    dirs = existing_cases(batch)
    assert len(dirs) == 20, (batch, len(dirs))
    meta_by_slug = {}
    if cases:
        for i, c in enumerate(cases, 1):
            meta_by_slug['%02d-%s' % (i, c[0])] = dict(feature=c[1], paper=c[2], page=c[3], note=c[4],
                                                        verdict_override=(list(c)[6] if len(c) > 6 else None))
    else:
        # salvaged case: derive std from pages.tsv? keep c++26 std passed in
        pass
    # per-row std from pages.tsv (lib-110 mixes C++26 and C++23 rows)
    prows = [l.rstrip('\n').split('\t') for l in open(os.path.join(batch, 'pages.tsv')) if l.strip()]
    def row_std(i):
        w = prows[i-1][0].strip() if i-1 < len(prows) else (std0 or 'c++26')
        return ('c++' + w[3:]).lower() if w.startswith('C++') else w.lower()
    # salvaged batches (no gen_cases.py): derive feature/page/paper from pages.tsv + old batch-result.tsv
    if not cases:
        old = {}
        oldp = os.path.join(batch, 'batch-result.tsv')
        if os.path.exists(oldp):
            for l in open(oldp):
                pp = l.rstrip('\n').split('\t')
                if len(pp) >= 9:
                    old[pp[0]] = pp
        for i, slug in enumerate(dirs, 1):
            if slug in meta_by_slug or i-1 >= len(prows):
                continue
            page = prows[i-1][1].strip()
            o = old.get(str(i))
            meta_by_slug[slug] = dict(feature=(o[1] if o else page), paper=(o[2] if o else '-'), page=page, note=None, verdict_override=None)
    sandbox = os.path.join(os.environ['W3_SANDBOX'], batch)
    os.makedirs(sandbox, exist_ok=True)
    t0 = time.time()
    results = {}
    with ThreadPoolExecutor(max_workers=JOBS) as ex:
        futs = []
        for i, slug in enumerate(dirs, 1):
            futs.append(ex.submit(process, batch, slug, i, row_std(i), meta_by_slug.get(slug), sandbox))
        for fu in futs:
            r = fu.result()
            results[r['slug']] = r
    rows = []
    for i, slug in enumerate(dirs, 1):
        r = results[slug]
        r['idx'] = i
        page = r['page'] or ''
        mirror = MIRROR + page.replace(' ', '_')
        write_outputs(r, mirror, gh_cache)
        fid = '%d' % i
        rows.append('\t'.join([fid, r['feature'], r['paper'], str(r['g']['cc']), str(r['c']['cc']), str(r['f']['cc']),
                               r['same'], r['verdict'], r['note'].replace('\t', ' ')]))
    with open(os.path.join(batch, 'batch-result.tsv'), 'w') as fh:
        fh.write('\n'.join(rows) + '\n')
    with open(os.path.join(batch, 'results.json'), 'w') as fh:
        json.dump({r['slug']: dict(gcc=r['g'], clang=r['c'], ftlc=r['f'], verdict=r['verdict'], note=r['note'], std=r['std'])
                   for r in results.values()}, fh, indent=1, ensure_ascii=False)
    from collections import Counter
    print(batch, sorted(set(r['std'] for r in results.values())), dict(Counter(r['verdict'] for r in results.values())), 'elapsed=%.0fs' % (time.time() - t0), flush=True)


if __name__ == '__main__':
    sandbox_root = os.environ.get('W3_SANDBOX')
    if not sandbox_root:
        print('set W3_SANDBOX to a /tmp mktemp dir'); sys.exit(2)
    gh_cache = {}
    for b in sys.argv[1:]:
        do_batch(b, gh_cache)
