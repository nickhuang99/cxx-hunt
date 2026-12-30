#!/usr/bin/env python3
"""lib100-wave1-06 driver: -std=c++11 -O0, ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7 (gcc16 headers)."""
import hashlib, os, subprocess, sys, tempfile, json
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
FTLC = "/mnt/sda2/clangdev/ftlc/bin/ftlc"
GCC = "/mnt/sda1/gccdev/install/bin/g++"
CLANG = "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
RUNLIB = "/mnt/sda1/gccdev/install/lib64"
CINC = ["-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0",
        "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu",
        "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/backward"]
CLINK = ["-L" + RUNLIB, "-lstdc++", "-lm"]
FLAGS = ["-std=c++11", "-O0"]


def cmd_for(kind, src, out):
    if kind == 'ftlc':
        return [FTLC] + FLAGS + [src, '-o', out]
    if kind == 'gcc':
        return [GCC] + FLAGS + [src, '-o', out]
    return [CLANG] + FLAGS + CINC + [src, '-o', out] + CLINK


def compile_run(kind, src, sandbox, tid):
    out = os.path.join(sandbox, '%s.%s' % (tid, kind))
    rundir = os.path.join(sandbox, 'run.%s.%s' % (tid, kind))
    os.makedirs(rundir, exist_ok=True)
    env = dict(os.environ)
    env['LD_LIBRARY_PATH'] = RUNLIB
    env['HOME'] = os.path.join(sandbox, 'home')
    env['TMPDIR'] = os.path.join(sandbox, 'tmp')
    if kind == 'ftlc':
        env['FTLC_NOCACHE'] = '1'
    else:
        env.pop('FTLC_NOCACHE', None)
    cmd = cmd_for(kind, src, out)
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=120)
        cc = p.returncode
        err = p.stderr
    except subprocess.TimeoutExpired:
        return dict(cc='TIMEOUT', run=None, out='', md5='-', err='compile timeout', cmd=cmd)
    rcc = None
    rout = ''
    if cc == 0 and os.path.isfile(out):
        try:
            r = subprocess.run([os.path.abspath(out)], capture_output=True, env=env, cwd=rundir, timeout=30)
            rcc = r.returncode
            rout = r.stdout.decode('utf-8', 'replace')
        except subprocess.TimeoutExpired:
            rcc = 'TIMEOUT'
    first = ''
    for line in err.splitlines():
        if 'error' in line.lower():
            first = line.strip()[:240]
            break
    m = hashlib.md5(rout.encode()).hexdigest()[:12] if rout else '-'
    return dict(cc=cc, run=rcc, out=rout, md5=m, err=first, cmd=cmd)


def evaluate(src, sandbox):
    tid = hashlib.md5(src.encode()).hexdigest()[:8]
    res = {}
    with ThreadPoolExecutor(max_workers=3) as ex:
        futs = {k: ex.submit(compile_run, k, src, sandbox, tid) for k in ('gcc', 'clang', 'ftlc')}
        for k, f in futs.items():
            res[k] = f.result()
    g, c, t = res['gcc'], res['clang'], res['ftlc']
    agree = (g['cc'] == c['cc'] == t['cc'])
    same_out = (g['cc'] == c['cc'] == t['cc'] == 0 and g['out'] == c['out'] == t['out'])
    return dict(gcc=g, clang=c, ftlc=t, agree=agree, same_out=same_out)


def result_block(name, ev):
    lines = ['## ' + name]
    for k, label in (('gcc', 'gcc  '), ('clang', 'clang'), ('ftlc', 'ftlc ')):
        r = ev[k]
        so = r['out'].replace('\n', '\\n')
        lines.append("%s cc=%s run=%s stdout='%s' md5=%s" % (label, r['cc'], r['run'] if r['run'] is not None else 'n/a', so[:400], r['md5']))
        if r['err']:
            lines.append('      stderr[0]: ' + r['err'])
    return '\n'.join(lines)
