#!/usr/bin/env python3
"""Compile+run all 174 unique pages three ways (cached in /tmp/w6/res.json), report diffs."""
import hashlib, json, os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from driver import compile_run, FLAGS, FTLC, GCC, CLANG, RUNLIB, CINC, CLINK

CACHE = '/tmp/w6/res.json'


def main():
    import cases_container, cases_io, cases_misc
    C = {}
    M = {}
    for m in (cases_container, cases_io, cases_misc):
        C.update(m.C)
        M.update(m.M)
    only = sys.argv[1:] or None
    from fixstr import fix_newlines
    C = {k: fix_newlines(v) for k, v in C.items()}
    pages = [p for p in C if not only or p in only]
    sandbox = '/tmp/w6/sand'
    os.makedirs(sandbox + '/home', exist_ok=True)
    os.makedirs(sandbox + '/tmp', exist_ok=True)
    srcdir = '/tmp/w6/src'
    os.makedirs(srcdir, exist_ok=True)
    cache = json.load(open(CACHE)) if os.path.exists(CACHE) else {}
    todo = []
    for p in pages:
        h = hashlib.md5(C[p].encode()).hexdigest()[:10]
        key = p
        if key in cache and cache[key].get('h') == h and not only:
            continue
        todo.append((p, h))
    print('todo', len(todo), 'cached', len(pages) - len(todo))

    def work(item):
        p, h = item
        src = os.path.join(srcdir, h + '.cpp')
        if not os.path.exists(src):
            open(src, 'w').write(C[p])
        res = {}
        with ThreadPoolExecutor(max_workers=3) as ex:
            futs = {k: ex.submit(compile_run, k, src, sandbox, h) for k in ('gcc', 'clang', 'ftlc')}
            for k, f in futs.items():
                res[k] = f.result()
        return p, dict(h=h, res=res)

    with ThreadPoolExecutor(max_workers=6) as ex:
        for p, r in ex.map(work, todo):
            cache[p] = r
    json.dump(cache, open(CACHE, 'w'), indent=0)

    # report
    for p in pages:
        r = cache[p]['res']
        g, c, t = r['gcc'], r['clang'], r['ftlc']
        flag = ''
        if not (g['cc'] == c['cc'] == t['cc']):
            flag = 'CC-DIFF'
        elif g['cc'] == 0 and not (g['out'] == c['out'] == t['out']):
            flag = 'OUT-DIFF'
        elif g['cc'] == 'TIMEOUT' or c['cc'] == 'TIMEOUT' or t['cc'] == 'TIMEOUT':
            flag = 'TIMEOUT'
        if flag or '--all' in sys.argv:
            print('%-6s %-42s gcc=%s/%s clang=%s/%s ftlc=%s/%s' % (
                flag, p, g['cc'], g['run'], c['cc'], c['run'], t['cc'], t['run']))
            if flag:
                for k in ('gcc', 'clang', 'ftlc'):
                    if r[k]['err']:
                        print('    %-5s err: %s' % (k, r[k]['err'][:180]))
                print('    gcc out=%r' % g['out'][:120])
                print('    cla out=%r' % c['out'][:120])
                print('    ftl out=%r' % t['out'][:120])


if __name__ == '__main__':
    main()
