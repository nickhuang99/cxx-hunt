#!/usr/bin/env python3
"""rerun_check.py — 复跑校验 lib-068..lib-071（复现 2026-12-30 结果，独立沙盒）。

对四个 batch 的每个 slug 目录里的 case.cpp 及 DIFF 附加源文件（repro_min.cpp /
repro_user_class.cpp）在三方（ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+gcc16头，
统一 -std=c++11 -O0）下重新编译+运行，与已提交 result.txt 的 cc / run rc / stdout md5 逐项比较。
所有中间文件落在 mktemp 沙盒（$TMPDIR 下），不写工作树。
用法： python3 rerun_check.py [batch ...]   （默认 lib-068..lib-071）
exit 0 = 全部一致；exit 1 = 有 mismatch/missing。
"""
import os, re, sys, json, tempfile, shutil, hashlib
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from driver import compile_run

TASKS = os.path.dirname(HERE)
BATCHES = sys.argv[1:] or ['lib-068', 'lib-069', 'lib-070', 'lib-071']
EXTRAS = ('case.cpp', 'repro_min.cpp', 'repro_user_class.cpp')

sbox = tempfile.mkdtemp(prefix='ftlc-rerun-')
os.makedirs(sbox + '/home'); os.makedirs(sbox + '/tmp')
srcdir = sbox + '/src'; os.makedirs(srcdir)
LINE = re.compile(r"^(gcc|clang|ftlc)\s+cc=(\S+) run=(\S+) stdout='(.*)' md5=(\S+)$")


def parse_result(path):
    out = {}; cur = None
    for ln in open(path):
        ln = ln.rstrip('\n')
        if ln.startswith('## '):
            cur = ln[3:].strip(); out[cur] = {}
        m = LINE.match(ln)
        if m and cur:
            out[cur][m.group(1)] = (m.group(2), m.group(3), m.group(5))
    return out


def do_one(args):
    batch, slug, fname = args
    src = os.path.join(TASKS, batch, slug, fname)
    code = open(src, 'rb').read()
    tid = hashlib.md5((batch + slug + fname).encode()).hexdigest()[:10] + '_' + hashlib.md5(code).hexdigest()[:4]
    wsrc = os.path.join(srcdir, tid + '.cpp')
    open(wsrc, 'wb').write(code)
    res = {}
    for k in ('gcc', 'clang', 'ftlc'):
        r = compile_run(k, wsrc, sbox, tid)
        res[k] = (str(r['cc']), str(r['run']) if r['run'] is not None else 'n/a', r['md5'])
    return (batch, slug, fname, res)


items = []
for b in BATCHES:
    for slug in sorted(os.listdir(os.path.join(TASKS, b))):
        d = os.path.join(TASKS, b, slug)
        if not os.path.isdir(d):
            continue
        for f in EXTRAS:
            if os.path.exists(os.path.join(d, f)):
                items.append((b, slug, f))
print('items', len(items), 'sandbox', sbox)
with ThreadPoolExecutor(max_workers=6) as ex:
    recs = list(ex.map(do_one, items))

mism = missing = checked = 0
report = []
for batch, slug, fname, res in recs:
    par = parse_result(os.path.join(TASKS, batch, slug, 'result.txt'))
    if fname not in par:
        missing += 1; report.append('MISSINGSECTION %s/%s %s' % (batch, slug, fname)); continue
    for k in ('gcc', 'clang', 'ftlc'):
        want = par[fname].get(k)
        got = res[k]
        checked += 1
        if want is None:
            missing += 1; report.append('MISSINGLINE %s/%s %s %s' % (batch, slug, fname, k))
        elif want != got:
            mism += 1; report.append('MISMATCH %s/%s %s %s: want=%s got=%s' % (batch, slug, fname, k, want, got))
print('checked', checked, 'mismatch', mism, 'missing', missing)
for r in report:
    print(r)
shutil.rmtree(sbox, ignore_errors=True)
sys.exit(0 if mism == 0 and missing == 0 else 1)
