#!/usr/bin/env python3
"""wave-1 seg 05/8: three-way (ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7) runner for lib-051..lib-063.
Reads <worktree>/findings/2026-12-30/ftlc-campaign/tasks/<batch>/<slug>/case.cpp, compiles + runs
in a mktemp sandbox, writes cmd.txt / result.txt / verdict.md and batch-result.tsv.
Usage: wave1_05_run.py [batch ...]   (default: lib-051..lib-063)
"""
import os, sys, subprocess, hashlib, concurrent.futures as cf

WT = "/home/nick/workspace/01a2c69f-8bd5-7748-ae93-b9f15ae0e0e2"
TASKS = WT + "/findings/2026-12-30/ftlc-campaign/tasks"
FTLC = "/mnt/sda2/clangdev/ftlc/bin/ftlc"
GCC = "/mnt/sda1/gccdev/install/bin/g++"
CLANG = "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
G16INC = "/mnt/sda1/gccdev/install/include/c++/16.2.0"
SANDBOX = os.environ.get("W105_SANDBOX") or "/tmp/ftlc-worker-TQhs49"
ENV = dict(os.environ)
ENV["LD_LIBRARY_PATH"] = "/mnt/sda1/gccdev/install/lib64"
ENV["FTLC_NOCACHE"] = "1"
ENV["HOME"] = SANDBOX + "/home"
ENV["TMPDIR"] = SANDBOX + "/tmp"
os.makedirs(ENV["HOME"], exist_ok=True)
os.makedirs(ENV["TMPDIR"], exist_ok=True)

STD = "-std=c++11"
OPT = "-O0"
CLANG_EXTRA = ["-nostdinc++", "-isystem", G16INC, "-isystem", G16INC + "/x86_64-pc-linux-gnu",
               "-isystem", G16INC + "/backward", "-L/mnt/sda1/gccdev/install/lib64", "-lstdc++"]
# per-case extra link flags parsed from a '// FLAGS:' first line in case.cpp
def extra_flags(src):
    for line in src.splitlines()[:3]:
        if line.startswith("// FLAGS:"):
            return line.split(":", 1)[1].split()
    return []

def run(cmd, cwd, timeout=60):
    try:
        p = subprocess.run(cmd, cwd=cwd, env=ENV, capture_output=True, timeout=timeout)
        return p.returncode, p.stdout, p.stderr
    except subprocess.TimeoutExpired:
        return 124, b"", b"TIMEOUT"

def firstline(b):
    for l in b.decode("utf-8", "replace").splitlines():
        if "error" in l.lower() or l.strip():
            if "error" in l.lower():
                return l[:300]
    for l in b.decode("utf-8", "replace").splitlines():
        if l.strip():
            return l[:300]
    return ""

ONLY = set()
def do_case(batch, slug):
    d = f"{TASKS}/{batch}/{slug}"
    case = f"{d}/case.cpp"
    if not os.path.exists(case):
        return (batch, slug, None)
    src = open(case).read()
    flags = extra_flags(src)
    wd = f"{SANDBOX}/w/{batch}/{slug}"
    os.makedirs(wd, exist_ok=True)
    for f in ("f.out", "g.out", "c.out", "out_f", "out_g", "out_c"):
        p = wd + "/" + f
        if os.path.exists(p):
            os.remove(p)
    ftlc_cmd = [FTLC, STD, OPT] + flags + [case, "-o", wd + "/out_f"]
    gcc_cmd = [GCC, STD, OPT] + flags + [case, "-o", wd + "/out_g"]
    clang_cmd = [CLANG, STD, OPT] + flags + [case, "-o", wd + "/out_c"] + CLANG_EXTRA
    cc = {}
    err = {}
    for k, cmd in (("ftlc", ftlc_cmd), ("gcc", gcc_cmd), ("clang", clang_cmd)):
        rc, so, se = run(cmd, wd)
        cc[k] = rc
        err[k] = (se + so).decode("utf-8", "replace")
    rr = {}
    out = {}
    for k in ("ftlc", "gcc", "clang"):
        pass
    bins = {"ftlc": wd + "/out_f", "gcc": wd + "/out_g", "clang": wd + "/out_c"}
    for k, b in bins.items():
        if cc[k] == 0 and os.path.exists(b):
            rc, so, se = run([b], wd)
            rr[k] = rc
            out[k] = so
            if se:
                err[k] += "\n[run stderr] " + se.decode("utf-8", "replace")[:300]
        else:
            rr[k] = None
    md5 = {k: hashlib.md5(out[k]).hexdigest() if k in out else None for k in ("ftlc", "gcc", "clang")}

    # ---- verdict
    gc, clc, fc = cc["gcc"], cc["clang"], cc["ftlc"]
    same_out = (md5["gcc"] is not None and md5["gcc"] == md5["clang"])
    if gc == 0 and clc == 0 and fc == 0:
        if rr["gcc"] == rr["clang"] == rr["ftlc"] == 0 and md5["gcc"] == md5["ftlc"]:
            verdict = "支持"
            note = f"三方同编译同输出 md5={md5['gcc'][:12]}"
        elif md5["gcc"] == md5["clang"] and md5["ftlc"] != md5["gcc"]:
            verdict = "DIFF"
            note = f"同编译但输出不同 gcc/clang md5={md5['gcc'][:12]} ftlc md5={md5['ftlc'][:12] if md5['ftlc'] else None}"
        elif rr["gcc"] == rr["clang"] and rr["ftlc"] != rr["gcc"]:
            verdict = "DIFF"
            note = f"run rc gcc/clang={rr['gcc']} ftlc={rr['ftlc']}"
        else:
            verdict = "支持"
            note = f"三方均编译运行 rc: gcc={rr['gcc']} clang={rr['clang']} ftlc={rr['ftlc']} md5 gcc={md5['gcc']} ftlc={md5['ftlc']}"
    elif gc == 0 and clc == 0 and fc != 0:
        verdict = "DIFF"
        note = f"gcc/clang 接受({gc}/{clc}) ftlc 拒({fc}): {firstline(err['ftlc'].encode())[:180]}"
    elif gc != 0 and clc != 0 and fc == 0:
        verdict = "DIFF"
        note = f"gcc/clang 拒({gc}/{clc}) ftlc 接受({fc}): {firstline(err['gcc'].encode())[:120]}"
    elif gc != 0 and clc != 0 and fc != 0:
        verdict = "拒绝"
        note = f"三方同拒 ({gc}/{clc}/{fc})"
    elif gc == clc:
        verdict = "DIFF"
        note = f"gcc={gc} clang={clc} ftlc={fc}"
    else:
        verdict = "DIFF"
        note = f"gcc != clang ({gc}/{clc}/{fc}) {firstline(err['gcc'].encode())[:100]} | {firstline(err['clang'].encode())[:100]} | {firstline(err['ftlc'].encode())[:100]}"

    # ---- write cmd.txt / result.txt / verdict.md
    with open(d + "/cmd.txt", "w") as f:
        f.write("# three-way compile+run for %s / %s  (sandbox: %s)\n" % (batch, slug, wd))
        for k, cmd in (("ftlc", ftlc_cmd), ("gcc", gcc_cmd), ("clang", clang_cmd)):
            f.write(" ".join(cmd) + "\n")
        f.write("\n# run each produced binary; compare stdout md5\n")
    with open(d + "/result.txt", "w") as f:
        f.write(f"batch={batch} slug={slug} std={STD} opt={OPT}\n")
        f.write(f"ftlc_cc={fc} gcc_cc={gc} clang_cc={clc}\n")
        f.write(f"gcc_run={rr['gcc']} clang_run={rr['clang']} ftlc_run={rr['ftlc']}\n")
        f.write(f"md5_gcc={md5['gcc']} md5_clang={md5['clang']} md5_ftlc={md5['ftlc']}\n")
        f.write(f"same_out(gcc==clang)={same_out} same_out(all)={md5['gcc'] is not None and md5['gcc']==md5['ftlc']==md5['clang']}\n")
        for k in ("gcc", "clang", "ftlc"):
            f.write(f"--- {k} {'stdout' if k in out else 'stderr'} ---\n")
            if k in out:
                f.write(out[k].decode("utf-8", "replace")[:2000] + "\n")
            f.write(f"--- {k} stderr (head) ---\n" + err[k][:1200] + "\n")
        f.write(f"verdict={verdict}\n")
    verdict_md = f"""# {batch} / {slug}

- std: {STD} {OPT}
- ftlc 0.5.5 cc={fc} run={rr['ftlc']}  ; gcc 16.2.0 cc={gc} run={rr['gcc']}  ; clang 23.1.7 cc={clc} run={rr['clang']}
- verdict: **{verdict}**
- note: {note}
- see cmd.txt / result.txt
"""
    if not os.path.exists(d + "/verdict.md") or verdict == "DIFF":
        open(d + "/verdict.md", "w").write(verdict_md)
    elif True:
        pass
    # keep verdict.md fresh but preserve DIFF extras: write verdict.md only if no diff-extras claim
    return (batch, slug, dict(fc=fc, gc=gc, clc=clc, rr=rr, md5=md5, verdict=verdict, note=note))

def main():
    global ONLY
    args = sys.argv[1:]
    ONLY = {a for a in args if "/" in a}
    batches = [a for a in args if "/" not in a] or (["lib-%03d" % i for i in range(51, 64)] if not ONLY else sorted({a.split("/")[0] for a in ONLY}))
    pass
    rows = []
    with cf.ThreadPoolExecutor(max_workers=8) as ex:
        futs = []
        for b in batches:
            bd = f"{TASKS}/{b}"
            if not os.path.isdir(bd):
                continue
            for slug in sorted(os.listdir(bd)):
                if os.path.isdir(f"{bd}/{slug}"):
                    if ONLY and f"{b}/{slug}" not in ONLY:
                        continue
                    futs.append(ex.submit(do_case, b, slug))
        for f in cf.as_completed(futs):
            rows.append(f.result())
    bybatch = {}
    for batch, slug, r in rows:
        bybatch.setdefault(batch, []).append((slug, r))
    for b in batches:
        items = sorted(bybatch.get(b, []))
        if not items:
            continue
        # merge with existing tsv rows (row 0 = slug path)
        old = {}
        tsp = f"{TASKS}/{b}/batch-result.tsv"
        if os.path.exists(tsp):
            for line in open(tsp):
                p = line.rstrip("\n").split("\t")
                if len(p) >= 9 and p[0] != "feature_id":
                    old[p[0]] = p
        with open(tsp, "w") as f:
            for slug, r in items:
                key = f"{b}/{slug}"
                if r is None:
                    if key in old:
                        f.write("\t".join(old[key]) + "\n")
                    continue
                prev = old.get(key)
                note = r["note"]
                paper = "-"
                if prev:
                    paper = prev[2] or "-"
                    if prev[7] == r["verdict"] and prev[8] and prev[8] != r["note"]:
                        note = prev[8]
                same = "true" if (r["md5"]["gcc"] is not None and r["md5"]["gcc"] == r["md5"]["clang"] == r["md5"]["ftlc"]) else "false"
                old[key] = [key, slug, paper, str(r["gc"]), str(r["clc"]), str(r["fc"]), same, r["verdict"], note]
                f.write("\t".join(old[key]) + "\n")
        vc = {}
        for slug, r in items:
            if r:
                vc[r["verdict"]] = vc.get(r["verdict"], 0) + 1
        print(b, len([1 for s, r in items if r]), vc)

if __name__ == "__main__":
    main()
