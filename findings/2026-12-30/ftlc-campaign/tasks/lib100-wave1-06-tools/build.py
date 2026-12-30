#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Write 12 batch dirs (lib-064..lib-075) under tasks/ : case dirs + batch-result.tsv."""
import hashlib, json, os, re, sys, subprocess, time
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from fixstr import fix_newlines
from driver import compile_run, FLAGS, FTLC, GCC, CLANG, RUNLIB, CINC, CLINK
import cases_container, cases_io, cases_misc
import diff_info

ROOT = os.path.dirname(HERE)  # .../tasks
C = {}
M = {}
for m in (cases_container, cases_io, cases_misc):
    C.update(m.C); M.update(m.M)
C = {k: fix_newlines(v) for k, v in C.items()}

matrix = '/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/matrix/untested-100-batches.tsv'
rows = [l.rstrip('\n').split('\t') for l in open(matrix)][1:]
sel = [r for r in rows if r[0] in ['lib-%03d' % i for i in range(64, 76)]]

cache = json.load(open('/tmp/w6/res.json'))
repro_cache_path = '/tmp/w6/repro_res.json'
rcache = json.load(open(repro_cache_path)) if os.path.exists(repro_cache_path) else {}
sandbox = '/tmp/w6/sand'

SPECIAL = {  # page -> special title/note for odd pages
    'container/vector bool/hash': 'std::hash<std::vector<bool>>',
    'keyword': 'C++ keywords (index page)',
    'identifier with special meaning/module': 'C++ identifier with special meaning: module (since C++20)',
}


def run_repro(name, code):
    if name in rcache and rcache[name].get('h') == hashlib.md5(code.encode()).hexdigest()[:10]:
        return rcache[name]['res']
    h = hashlib.md5(code.encode()).hexdigest()[:10]
    srcdir = '/tmp/w6/rep'
    os.makedirs(srcdir, exist_ok=True)
    src = os.path.join(srcdir, h + '.cpp')
    open(src, 'w').write(code)
    res = {}
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(max_workers=3) as ex:
        futs = {k: ex.submit(compile_run, k, src, sandbox, 'r' + h) for k in ('gcc', 'clang', 'ftlc')}
        for k, f in futs.items():
            res[k] = f.result()
    rcache[name] = dict(h=h, res=res)
    json.dump(rcache, open(repro_cache_path, 'w'), indent=0)
    return res


def slugify(page):
    s = page.replace(' ', '_')
    return s


def block(name, res):
    lines = ['## ' + name]
    for k, lab in (('gcc', 'gcc  '), ('clang', 'clang'), ('ftlc', 'ftlc ')):
        r = res[k]
        so = r['out'].replace('\n', '\\n')
        lines.append("%s cc=%s run=%s stdout='%s' md5=%s" % (lab, r['cc'], r['run'] if r['run'] is not None else 'n/a', so[:400], r['md5']))
        if r['err']:
            lines.append('      stderr[0]: ' + r['err'])
    return '\n'.join(lines)


def cmds(src_path, res, stdline='-std=c++11 -O0'):
    out = []
    out.append('# three-way compile+run commands (all with %s)' % stdline)
    out.append('# sandbox: export FTLC_SANDBOX=$(mktemp -d /tmp/ftlc-worker-XXXXXX); mkdir -p $FTLC_SANDBOX/home $FTLC_SANDBOX/tmp')
    out.append('# ftlc 0.5.5:   FTLC_NOCACHE=1 HOME=$FTLC_SANDBOX/home TMPDIR=$FTLC_SANDBOX/tmp %s %s <src> -o <out>' % (FTLC, stdline))
    out.append('# gcc 16.2.0:   LD_LIBRARY_PATH=%s %s %s <src> -o <out>' % (RUNLIB, GCC, stdline))
    out.append('# clang 23.1.7: LD_LIBRARY_PATH=%s %s %s -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward <src> -o <out> -L%s -lstdc++ -lm' % (RUNLIB, CLANG, stdline, RUNLIB))
    out.append('# run: LD_LIBRARY_PATH=%s <out> (fresh cwd); echo $?' % RUNLIB)
    for k in ('ftlc', 'gcc', 'clang'):
        c = ' '.join(res[k]['cmd'])
        out.append('%s  # cc=%s run=%s' % (c.replace('/tmp/w6/src/', '').replace('/tmp/w6/rep/', ''), res[k]['cc'], res[k]['run']))
    return '\n'.join(out) + '\n'


def verdict_md(page, slug, title, why, res, dimp=None):
    g, cl, t = res['gcc'], res['clang'], res['ftlc']
    all_ok = g['cc'] == cl['cc'] == t['cc'] == 0 and g['out'] == cl['out'] == t['out']
    all_rej = g['cc'] == cl['cc'] == t['cc'] != 0
    L = []
    L.append('# %s — %s' % (slug, 'DIFF' if dimp is not None else ('支持' if all_ok else ('拒绝' if all_rej else 'DIFF'))))
    L.append('')
    L.append('**Feature**: %s' % title)
    L.append('**Page**: %s' % page)
    L.append('')
    L.append('## 为什么看这页（why）')
    L.append(why)
    L.append('')
    L.append('## 本地文档')
    L.append('/mnt/sda3/diabloforum/cpp-20250209/en/cpp/%s.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/' % page.replace(' ', '_'))
    L.append('')
    L.append('## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）')
    L.append('| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |')
    L.append('|---|---|---|---|---|---|')
    for name in ('case.cpp',):
        L.append('| case.cpp | %s | %s | %s | gcc=%s clang=%s ftlc=%s | %s |' % (
            g['cc'], cl['cc'], t['cc'], g['run'], cl['run'], t['run'],
            ('same md5 %s' % g['md5']) if all_ok else ('gcc=%r ftlc=%r' % (g['out'][:60], t['out'][:60]))))
    if dimp:
        L.append('')
        L.append('反例/越界探针：')
        rr = dimp['_res']
        L.append('- repro_min.cpp：gcc_cc=%s clang_cc=%s ftlc_cc=%s（ftlc run=%s，out=%r）→ DIFF，见 dedup-search.txt / issue-draft.md' % (
            rr['gcc']['cc'], rr['clang']['cc'], rr['ftlc']['cc'], rr['ftlc']['run'], rr['ftlc']['out'][:60]))
        for name in sorted(dimp.get('extra', {})):
            er = dimp['_res_extra'][name]
            L.append('- %s：gcc_cc=%s clang_cc=%s ftlc_cc=%s（ftlc run=%s）' % (name, er['gcc']['cc'], er['clang']['cc'], er['ftlc']['cc'], er['ftlc']['run']))
    L.append('')
    if dimp is not None:
        L.append('**Verdict: DIFF** — %s' % dimp['note'])
        L.append('')
        L.append('ISO/cppreference：%s' % dimp['ref'])
    elif all_ok:
        L.append('**Verdict: 支持** — case.cpp 三方 cc=0/run=0 输出逐字节一致（md5 %s）。' % g['md5'])
    elif all_rej:
        L.append('**Verdict: 拒绝** — case.cpp 三方一致拒绝（cc=%s/%s/%s）；该页成员/实体在 -std=c++11 下不可用，属标准版本或标准约束要求，非编译器缺陷。' % (g['cc'], cl['cc'], t['cc']))
    else:
        L.append('**Verdict: DIFF** — see result.txt')
    L.append('')
    L.append('原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。')
    return '\n'.join(L) + '\n'


def dedup_txt(page, dimp):
    L = ['# dedup search — %s (%s)' % (dimp['stage'], page),
         '# method: GitHub search API anonymous, 2026-12-30, q=repo:rysana-os/ftlc is:issue <kw>',
         dimp['dedup'],
         'conclusion: NEW candidate' if dimp.get('draft_title') else 'conclusion: same candidate as the sibling page (see its issue-draft.md)']
    return '\n'.join(L) + '\n'


def issue_draft(page, dimp, slug):
    rr = dimp['_res']
    g, cl, t = rr['gcc'], rr['clang'], rr['ftlc']
    return '''# issue-draft — NEW candidate: %s

**Title**: %s

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8  **Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)

### Summary
Page `%s`. %s

### Minimal repro (`repro_min.cpp`)
```cpp
%s```

### Actual vs expected (-std=c++11 -O0)
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | %s | %s | %r |
| clang 23.1.7 (gcc 16 headers) | %s | %s | %r |
| **ftlc 0.5.5** | %s | %s | %r |
| ftlc stderr[0] | %s | | |

### Standard reference
- %s
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/%s.html`; ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/`.

### Dedup
%s
''' % (dimp['draft_title'], dimp['draft_title'], page, dimp['reason'],
       dimp['repro'],
       g['cc'], g['run'], g['out'], cl['cc'], cl['run'], cl['out'], t['cc'], t['run'], t['out'],
       t['err'] or '-', dimp['ref'], page.replace(' ', '_'), dimp['dedup'])


def main():
    # 1) run all repros first (cache)
    for page, dimp in diff_info.DIFF.items():
        dimp['_res'] = run_repro('repro_min:' + page, dimp['repro'])
        dimp['_res_extra'] = {}
        for name, code in dimp.get('extra', {}).items():
            dimp['_res_extra'][name] = run_repro('extra:' + name, code)

    for r in sel:
        bid, std, size, pages_s = r[0], r[1], r[2], r[3]
        pages = pages_s.split(',')
        bdir = os.path.join(ROOT, bid)
        os.makedirs(bdir, exist_ok=True)
        tsv = []
        used = {}
        for i, page in enumerate(pages, 1):
            code = C[page]
            res = cache[page]['res']
            g, cl, t = res['gcc'], res['clang'], res['ftlc']
            title, why = M[page]
            title = SPECIAL.get(page, title)
            base = '%02d-%s' % (i, slugify(page).replace('/', '-').replace('_', '-'))
            n = used.get(base, 0) + 1
            used[base] = n
            slug = base if n == 1 else base + '-dup%d' % n
            cdir = os.path.join(bdir, slug)
            os.makedirs(cdir, exist_ok=True)
            open(os.path.join(cdir, 'case.cpp'), 'w').write(code)
            all_ok = g['cc'] == cl['cc'] == t['cc'] == 0 and g['out'] == cl['out'] == t['out']
            all_rej = g['cc'] == cl['cc'] == t['cc'] != 0
            dimp = diff_info.DIFF.get(page)
            rtxt = [block('case.cpp', res)]
            cmds_txt = cmds('case.cpp', res)
            if dimp is not None:
                d = dict(dimp)
                d['stage'] = slug
                open(os.path.join(cdir, 'repro_min.cpp'), 'w').write(d['repro'])
                rtxt.append(block('repro_min.cpp', d['_res']))
                cmds_txt += cmds('repro_min.cpp', d['_res']).split('\n', 5)[5] if False else ''
                for name, c2 in d.get('extra', {}).items():
                    open(os.path.join(cdir, name), 'w').write(c2)
                    rtxt.append(block(name, d['_res_extra'][name]))
                    cmds_txt += '\n'.join(' '.join(d['_res_extra'][name][k]['cmd']) + '  # cc=%s' % d['_res_extra'][name][k]['cc'] for k in ('ftlc', 'gcc', 'clang')) + '\n'
                cmds_txt += '\n'.join(' '.join(d['_res'][k]['cmd']) + '  # cc=%s' % d['_res'][k]['cc'] for k in ('ftlc', 'gcc', 'clang')) + '\n'
                open(os.path.join(cdir, 'dedup-search.txt'), 'w').write(dedup_txt(page, d))
                if d.get('draft_title'):
                    open(os.path.join(cdir, 'issue-draft.md'), 'w').write(issue_draft(page, d, slug))
            open(os.path.join(cdir, 'result.txt'), 'w').write('\n\n'.join(rtxt) + '\n')
            open(os.path.join(cdir, 'cmd.txt'), 'w').write(cmds_txt)
            open(os.path.join(cdir, 'verdict.md'), 'w').write(verdict_md(page, slug, title, why, res, dimp))
            if dimp is not None:
                verdict = 'DIFF'
                note = dimp['note']
                if all_ok:
                    note = 'case 正例三方一致 md5 %s；%s' % (g['md5'], note)
                run_same = 'true' if all_ok else 'false'
            elif all_ok:
                verdict = '支持'
                note = 'case 三方一致 md5 %s（cc=0 run=0 stdout 逐字节一致）' % g['md5']
                run_same = 'true'
            elif all_rej:
                verdict = '拒绝'
                note = 'case 三方一致拒绝 cc=%s/%s/%s（%s 在 -std=c++11 下不可用/受约束）' % (g['cc'], cl['cc'], t['cc'], page)
                run_same = 'false'
            else:
                verdict = 'DIFF'
                note = '未登记 DIFF 候选（异常）'
                run_same = 'false'
            gcc_cc = g['cc']; cl_cc = cl['cc']; ft_cc = t['cc']
            tsv.append('\t'.join([slug, title, 'C++11 (N3337)', str(gcc_cc), str(cl_cc), str(ft_cc), run_same, verdict, note]))
        open(os.path.join(bdir, 'batch-result.tsv'), 'w').write('\n'.join(tsv) + '\n')
        print(bid, 'rows', len(tsv) - 1)


if __name__ == '__main__':
    main()
