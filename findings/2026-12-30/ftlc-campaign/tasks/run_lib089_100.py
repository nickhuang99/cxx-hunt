#!/usr/bin/env python3
"""Three-way runner for lib-089..lib-100 (ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7, -std=c++11 -O0).

For every <batch>/<slug>/case.cpp (and any repro_min.cpp / probe_*.cpp present),
compiles+runs with all three compilers in a fresh sandbox, and writes
<slug>/result.txt and <slug>/cmd.txt.
"""
import concurrent.futures as cf
import hashlib, os, subprocess, sys, tempfile

FTLC = "/mnt/sda2/clangdev/ftlc/bin/ftlc"
GCC = "/mnt/sda1/gccdev/install/bin/g++"
CLANG = "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
RUNLIB = "/mnt/sda1/gccdev/install/lib64"
CLANG_INC = ["-nostdinc++", "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0",
             "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu",
             "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/backward",
             "-isystem", "/usr/include", "-isystem", "/usr/include/x86_64-linux-gnu"]
CLANG_LINK = ["-L/mnt/sda1/gccdev/install/lib64", "-lstdc++", "-lm"]
FLAGS = ["-std=c++11", "-O0"]

SANDBOX = tempfile.mkdtemp(prefix="ftlc-worker-", dir="/tmp")
for sub in ("home", "tmp"):
    os.makedirs(os.path.join(SANDBOX, sub), exist_ok=True)


def env_for(ftlc=False):
    e = dict(os.environ)
    e["LD_LIBRARY_PATH"] = RUNLIB
    e["HOME"] = os.path.join(SANDBOX, "home")
    e["TMPDIR"] = os.path.join(SANDBOX, "tmp")
    e.pop("FTLC_NOCACHE", None)
    if ftlc:
        e["FTLC_NOCACHE"] = "1"
    return e


def compile_run(kind, src, workdir):
    out = os.path.join(workdir, "out")
    if kind == "ftlc":
        cmd = [FTLC] + FLAGS + [src, "-o", out]
        env = env_for(True)
    elif kind == "gcc":
        cmd = [GCC] + FLAGS + [src, "-o", out]
        env = env_for()
    else:
        cmd = [CLANG] + FLAGS + CLANG_INC + [src, "-o", out] + CLANG_LINK
        env = env_for()
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=300)
        cc, err = p.returncode, p.stderr
    except Exception as ex:
        cc, err = 99, "SPAWN-ERROR: %s" % ex
    rrc, rout = None, ""
    if cc == 0 and os.path.isfile(out):
        try:
            r = subprocess.run([out], capture_output=True, env=env, cwd=workdir, timeout=60)
            rrc = r.returncode
            rout = r.stdout.decode("utf-8", "replace")
        except Exception as ex:
            rrc, rout = None, "RUN-ERROR: %s" % ex
    return dict(cc=cc, err=err, run=rrc, out=rout, cmd=" ".join(cmd))


def first_error(err):
    for ln in err.splitlines():
        if "error" in ln.lower():
            return ln.strip()[:240]
    return err.strip().splitlines()[0][:240] if err.strip() else ""


def run_slug(slugdir):
    cpps = sorted(f for f in os.listdir(slugdir) if f.endswith(".cpp"))
    cpps = [c for c in cpps if c == "case.cpp"] + [c for c in cpps if c != "case.cpp"]
    rel = os.path.basename(os.path.dirname(slugdir)) + "/" + os.path.basename(slugdir)
    lines = ["# %s - three-way -std=c++11 -O0 (sandbox %s)" % (rel, SANDBOX), ""]
    cmdlines = []
    cmdlines.append("# three-way compile+run commands (all with %s)" % " ".join(FLAGS))
    cmdlines.append("# sandbox: export FTLC_SANDBOX=$(mktemp -d /tmp/ftlc-worker-XXXXXX); mkdir -p $FTLC_SANDBOX/home $FTLC_SANDBOX/tmp")
    cmdlines.append("# ftlc 0.5.5:   FTLC_NOCACHE=1 HOME=$FTLC_SANDBOX/home TMPDIR=$FTLC_SANDBOX/tmp %s %s <src> -o <out>" % (FTLC, " ".join(FLAGS)))
    cmdlines.append("# gcc 16.2.0:   LD_LIBRARY_PATH=%s %s %s <src> -o <out>" % (RUNLIB, GCC, " ".join(FLAGS)))
    cmdlines.append("# clang 23.1.7: LD_LIBRARY_PATH=%s %s %s %s <src> -o <out> %s" % (RUNLIB, CLANG, " ".join(FLAGS), " ".join(CLANG_INC), " ".join(CLANG_LINK)))
    cmdlines.append("# run: in a FRESH cwd per compiler; LD_LIBRARY_PATH=%s <out>; echo $?" % RUNLIB)
    cmdlines.append("# wrapper: python3 ../../run_batch.py %s" % os.path.basename(slugdir))
    cmdlines.append("")
    summary = {}
    for c in cpps:
        src = os.path.join(slugdir, c)
        stem = c[:-4]
        res = {}
        for kind in ("ftlc", "gcc", "clang"):
            wd = os.path.join(SANDBOX, rel.replace("/", "__"), stem, kind)
            os.makedirs(wd, exist_ok=True)
            r = compile_run(kind, src, wd)
            res[kind] = r
            cmdlines.append("%s  # cc=%d run=%s" % (r["cmd"], r["cc"], "n/a" if r["run"] is None else r["run"]))
        lines.append("## %s" % c)
        for kind in ("gcc", "clang", "ftlc"):
            r = res[kind]
            md5 = hashlib.md5(r["out"].encode()).hexdigest()[:12] if r["out"] else "-"
            lines.append("%-5s cc=%d run=%s stdout=%r md5=%s" % (
                kind, r["cc"], "n/a" if r["run"] is None else r["run"], r["out"][:400], md5))
            if r["cc"] != 0:
                lines.append("      stderr[0]: %s" % first_error(r["err"]))
            elif r["err"].strip():
                for ln in r["err"].splitlines():
                    if "warning" in ln.lower():
                        lines.append("      warnings[0]: %s" % ln.strip()[:200])
                        break
        same_out = (res["gcc"]["out"] == res["clang"]["out"] == res["ftlc"]["out"]
                    and res["gcc"]["cc"] == res["clang"]["cc"] == res["ftlc"]["cc"] == 0
                    and res["gcc"]["run"] == res["clang"]["run"] == res["ftlc"]["run"])
        lines.append("same_out=%s" % ("true" if same_out else "false"))
        lines.append("")
        summary[c] = res
    with open(os.path.join(slugdir, "result.txt"), "w") as f:
        f.write("\n".join(lines))
    with open(os.path.join(slugdir, "cmd.txt"), "w") as f:
        f.write("\n".join(cmdlines) + "\n")
    return rel, summary


def main():
    root = os.path.dirname(os.path.abspath(__file__))
    args = sys.argv[1:]
    direct = [a for a in args if "/" in a]
    batches = [a for a in args if "/" not in a] or ([] if direct else ["lib-%03d" % i for i in range(89, 101)])
    slugs = [os.path.abspath(a) for a in direct]
    for b in batches:
        bd = os.path.join(root, b)
        if not os.path.isdir(bd):
            continue
        if os.path.isfile(os.path.join(bd, "case.cpp")):
            slugs.append(bd)
            continue
        for d in sorted(os.listdir(bd)):
            p = os.path.join(bd, d)
            if os.path.isdir(p) and os.path.isfile(os.path.join(p, "case.cpp")):
                slugs.append(p)
    print("sandbox:", SANDBOX, "slugs:", len(slugs), flush=True)
    with cf.ThreadPoolExecutor(max_workers=8) as ex:
        for rel, summary in ex.map(run_slug, slugs):
            cs = summary.get("case.cpp", {})
            print("%-70s ftlc=%s gcc=%s clang=%s" % (rel, cs.get("ftlc", {}).get("cc"), cs.get("gcc", {}).get("cc"), cs.get("clang", {}).get("cc")), flush=True)
    print("sandbox:", SANDBOX)


if __name__ == "__main__":
    main()
