#!/usr/bin/env python3
"""cpp11-batch-06 three-way runner: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7, -std=c++11 -O0."""
import hashlib, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
FTLC = "/mnt/sda2/clangdev/ftlc/bin/ftlc"
GCC = "/mnt/sda1/gccdev/install/bin/g++"
CLANG = "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
RUNLIB = "/mnt/sda1/gccdev/install/lib64"
CLANG_INC = ["-nostdinc++", "-isystem", "/usr/include/c++/11", "-isystem", "/usr/include/x86_64-linux-gnu/c++/11",
             "-isystem", "/usr/include", "-isystem", "/usr/include/x86_64-linux-gnu"]
CLANG_LINK = ["-L/usr/lib/gcc/x86_64-linux-gnu/11", "-lstdc++", "-lm"]
FLAGS = ["-std=c++11", "-O0"]
FEATURES = [
    "floating-point-environment",
    "discard-block-engine",
    "independent-bits-engine",
    "shuffle-order-engine",
    "generate-canonical",
    "uniform-int-distribution",
    "uniform-real-distribution",
    "random-device",
    "linear-congruential-engine",
    "mersenne-twister-engine",
    "subtract-with-carry-engine",
    "bernoulli-distribution",
    "binomial-distribution",
    "negative-binomial-distribution",
    "geometric-distribution",
    "poisson-distribution",
    "exponential-distribution",
    "gamma-distribution",
    "weibull-distribution",
    "extreme-value-distribution",
]

def build(kind, src, out, sb):
    env = dict(os.environ); env["LD_LIBRARY_PATH"] = RUNLIB
    env["HOME"] = os.path.join(sb, "home"); env["TMPDIR"] = os.path.join(sb, "tmp")
    if kind == "ftlc":
        env["FTLC_NOCACHE"] = "1"; cmd = [FTLC] + FLAGS + [src, "-o", out]
    elif kind == "gcc":
        cmd = [GCC] + FLAGS + [src, "-o", out]
    else:
        cmd = [CLANG] + FLAGS + CLANG_INC + [src, "-o", out] + CLANG_LINK
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=400)
        return p.returncode, p.stderr, " ".join(cmd)
    except subprocess.TimeoutExpired:
        return 124, "TIMEOUT", " ".join(cmd)

def runb(path, sb):
    if not (os.path.isfile(path) and os.access(path, os.X_OK)): return None, ""
    env = dict(os.environ); env["LD_LIBRARY_PATH"] = RUNLIB
    try:
        p = subprocess.run([path], capture_output=True, env=env, timeout=120)
        return p.returncode, p.stdout.decode("utf-8", "replace")
    except Exception as e:
        return None, "RUN-ERROR %s" % e

def firsterr(err):
    for l in err.splitlines():
        if "error" in l.lower(): return l.strip()[:240]
    return ""

def main():
    sb = tempfile.mkdtemp(prefix="ftlc-worker-", dir="/tmp")
    os.makedirs(os.path.join(sb, "home"), exist_ok=True); os.makedirs(os.path.join(sb, "tmp"), exist_ok=True)
    only = sys.argv[1:] or None
    for feat in FEATURES:
        if only and feat not in only: continue
        d = os.path.join(HERE, feat)
        if not os.path.isdir(d): continue
        cpps = sorted(f for f in os.listdir(d) if f.endswith(".cpp"))
        cpps = [c for c in cpps if c == "case.cpp"] + [c for c in cpps if c != "case.cpp"]
        lines = ["# %s — three-way -std=c++11 -O0 (sandbox %s)" % (feat, sb), ""]
        cmdlines = [
            "# three-way commands: -std=c++11 -O0",
            "# ftlc 0.5.5:   FTLC_NOCACHE=1 %s %s <src> -o <out>" % (FTLC, " ".join(FLAGS)),
            "# gcc 16.2.0:   LD_LIBRARY_PATH=%s %s %s <src> -o <out>" % (RUNLIB, GCC, " ".join(FLAGS)),
            "# clang 23.1.7: LD_LIBRARY_PATH=%s %s %s %s <src> -o <out> %s" % (RUNLIB, CLANG, " ".join(FLAGS), " ".join(CLANG_INC), " ".join(CLANG_LINK)),
            "# run: LD_LIBRARY_PATH=%s <out>; echo $?" % RUNLIB,
            "# wrapper: python3 ../run_batch.py %s  (sandbox: %s)" % (feat, sb), ""]
        for c in cpps:
            src = os.path.join(d, c); stem = c[:-4]; res = {}
            for k in ("ftlc", "gcc", "clang"):
                out = os.path.join(sb, "%s_%s_%s.out" % (feat, stem, k))
                rc, err, cmd = build(k, src, out, sb)
                rrc, rout = runb(out, sb)
                res[k] = dict(cc=rc, err=err, run=rrc, out=rout)
                cmdlines.append("%s  # rc=%d" % (cmd, rc))
            lines.append("## %s" % c)
            for k in ("gcc", "clang", "ftlc"):
                r = res[k]
                md5 = hashlib.md5(r["out"].encode()).hexdigest()[:12] if r["out"] else "-"
                lines.append("%-5s cc=%d run=%s stdout=%r md5=%s" % (k, r["cc"], "n/a" if r["run"] is None else r["run"], r["out"][:400], md5))
                if r["cc"] != 0: lines.append("      stderr[0]: %s" % firsterr(r["err"]))
            lines.append("")
        open(os.path.join(d, "result.txt"), "w").write("\n".join(lines) + "\n")
        open(os.path.join(d, "cmd.txt"), "w").write("\n".join(cmdlines) + "\n")
        print("done", feat, flush=True)

if __name__ == "__main__":
    main()
