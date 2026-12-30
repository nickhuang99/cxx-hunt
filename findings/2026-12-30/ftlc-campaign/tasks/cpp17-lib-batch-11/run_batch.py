#!/usr/bin/env python3
"""cpp17-lib-batch-11 three-way runner: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7, -std=c++17 -O0.

Reads <feature-id>/case.cpp (and any extra *.cpp in the same dir) under this
directory, compiles+runs each in a fresh /tmp/ftlc-worker-XXXXXX sandbox
(FTLC_NOCACHE=1, nested HOME/TMPDIR, per-compiler fresh cwd run dir), writes
<feature-id>/result.txt and <feature-id>/cmd.txt.
"""
import hashlib, os, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
FTLC = "/mnt/sda2/clangdev/ftlc/bin/ftlc"
GCC = "/mnt/sda1/gccdev/install/bin/g++"
CLANG = "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
RUNLIB = "/mnt/sda1/gccdev/install/lib64"
CLANG_INC = ["-isystem", "/usr/include/c++/11", "-isystem", "/usr/include/x86_64-linux-gnu/c++/11"]
CLANG_LINK = ["-L/usr/lib/gcc/x86_64-linux-gnu/11", "-lstdc++", "-lm"]
FLAGS = ["-std=c++17", "-O0"]

FEATURES = [
    "01-pmr-new-delete-resource",
    "02-pmr-null-memory-resource",
    "03-pmr-synchronized-pool-resource",
    "04-pmr-unsynchronized-pool-resource",
    "05-pmr-monotonic-buffer-resource",
    "06-pmr-pool-options",
    "07-owner-less",
    "08-align-val-t",
    "09-new-delete-resource",
    "10-null-memory-resource",
    "11-pool-options",
    "12-synchronized-pool-resource",
    "13-unsynchronized-pool-resource",
    "14-monotonic-buffer-resource",
    "15-pointer-casts",
    "16-set-new-handler",
    "17-object-access-launder",
    "18-uninitialized-fill",
    "19-scoped-allocator-deduction-guides",
    "20-raw-storage-iterator-base",
]


def run_compiler(kind, src, outpath, sandbox):
    env = dict(os.environ)
    env["LD_LIBRARY_PATH"] = RUNLIB
    env["HOME"] = os.path.join(sandbox, "home")
    env["TMPDIR"] = os.path.join(sandbox, "tmp")
    env.pop("FTLC_NOCACHE", None)
    if kind == "ftlc":
        env["FTLC_NOCACHE"] = "1"
        cmd = [FTLC] + FLAGS + [src, "-o", outpath]
    elif kind == "gcc":
        cmd = [GCC] + FLAGS + [src, "-o", outpath]
    else:
        cmd = [CLANG] + FLAGS + CLANG_INC + [src, "-o", outpath] + CLANG_LINK
    p = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=300)
    return p.returncode, p.stderr, " ".join(cmd)


def run_binary(path, cwd, sandbox):
    if not os.path.isfile(path) or not os.access(path, os.X_OK):
        return None, ""
    env = dict(os.environ)
    env["LD_LIBRARY_PATH"] = RUNLIB
    env["HOME"] = os.path.join(sandbox, "home")
    env["TMPDIR"] = os.path.join(sandbox, "tmp")
    try:
        p = subprocess.run([path], capture_output=True, env=env, cwd=cwd, timeout=60)
        return p.returncode, p.stdout.decode("utf-8", "replace")
    except Exception as e:  # noqa
        return None, "RUN-ERROR: %s" % e


def _rel(line):
    return line.replace(HERE + "/", "").strip()[:240]


def first_error(stderr):
    for line in stderr.splitlines():
        if "error" in line.lower():
            return _rel(line)
    return ""


def first_warning(stderr):
    for line in stderr.splitlines():
        if "warning" in line.lower():
            return _rel(line)
    return ""


def main():
    sandbox = tempfile.mkdtemp(prefix="ftlc-worker-", dir="/tmp")
    os.makedirs(os.path.join(sandbox, "home"), exist_ok=True)
    os.makedirs(os.path.join(sandbox, "tmp"), exist_ok=True)
    print("sandbox:", sandbox)
    only = sys.argv[1:] or None
    for feat in FEATURES:
        if only and feat not in only:
            continue
        d = os.path.join(HERE, feat)
        if not os.path.isdir(d):
            print("MISSING DIR", feat)
            continue
        cpps = sorted(f for f in os.listdir(d) if f.endswith(".cpp"))
        cpps = [c for c in cpps if c == "case.cpp"] + [c for c in cpps if c != "case.cpp"]
        lines = []
        cmdlines = []
        cmdlines.append("# three-way compile+run commands (all with %s)" % " ".join(FLAGS))
        cmdlines.append("# sandbox: export FTLC_SANDBOX=$(mktemp -d /tmp/ftlc-worker-XXXXXX); mkdir -p $FTLC_SANDBOX/home $FTLC_SANDBOX/tmp")
        cmdlines.append("# ftlc 0.5.5:   FTLC_NOCACHE=1 HOME=$FTLC_SANDBOX/home TMPDIR=$FTLC_SANDBOX/tmp %s %s <src> -o <out>" % (FTLC, " ".join(FLAGS)))
        cmdlines.append("# gcc 16.2.0:   LD_LIBRARY_PATH=%s %s %s <src> -o <out>" % (RUNLIB, GCC, " ".join(FLAGS)))
        cmdlines.append("# clang 23.1.7: LD_LIBRARY_PATH=%s %s %s %s <src> -o <out> %s" % (RUNLIB, CLANG, " ".join(FLAGS), " ".join(CLANG_INC), " ".join(CLANG_LINK)))
        cmdlines.append("# run: in a FRESH cwd per compiler (the case creates its own relative tree), LD_LIBRARY_PATH=%s <out>; echo $?" % RUNLIB)
        cmdlines.append("# wrapper: python3 ../run_batch.py %s" % feat)
        cmdlines.append("")
        for c in cpps:
            src = os.path.join(d, c)
            stem = c[:-4]
            res = {}
            for kind in ("ftlc", "gcc", "clang"):
                rd = os.path.join(sandbox, feat, stem, kind)
                os.makedirs(rd, exist_ok=True)
                out = os.path.join(rd, "out")
                rc, err, cmd = run_compiler(kind, src, out, sandbox)
                rrc, rout = run_binary(out, rd, sandbox)
                res[kind] = dict(cc=rc, err=err, run=rrc, out=rout, cmd=cmd)
                cmdlines.append("%s  # cc=%d run=%s" % (cmd, rc, "n/a" if rrc is None else rrc))
            lines.append("## %s" % c)
            for kind in ("gcc", "clang", "ftlc"):
                r = res[kind]
                lines.append("%-5s cc=%d run=%s stdout=%r md5=%s" % (
                    kind, r["cc"],
                    "n/a" if r["run"] is None else r["run"],
                    r["out"][:400],
                    hashlib.md5(r["out"].encode()).hexdigest()[:12] if r["out"] else "-"))
                if r["cc"] != 0:
                    lines.append("      stderr[0]: %s" % first_error(r["err"]))
                elif r["err"].strip():
                    lines.append("      warnings[0]: %s" % first_warning(r["err"]))
            lines.append("")
        with open(os.path.join(d, "result.txt"), "w") as f:
            f.write("\n".join(lines))
        with open(os.path.join(d, "cmd.txt"), "w") as f:
            f.write("\n".join(cmdlines) + "\n")
        print("=== " + feat)
        print("\n".join(lines))
    print("sandbox:", sandbox)


if __name__ == "__main__":
    main()
