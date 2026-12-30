#!/usr/bin/env python3
"""cpp20-lib-batch-24 three-way runner: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7, -std=c++20 -O0.

Reads <feature-id>/*.cpp under this directory, compiles+runs each in a fresh
/tmp/ftlc-worker-XXXXXX sandbox (FTLC_NOCACHE=1), writes <feature-id>/result.txt
and <feature-id>/cmd.txt.
"""
import hashlib, os, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
FTLC = "/mnt/sda2/clangdev/ftlc/bin/ftlc"
GCC = "/mnt/sda1/gccdev/install/bin/g++"
CLANG = "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
RUNLIB = "/mnt/sda1/gccdev/install/lib64"
CLANG_INC = ["-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0",
             "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu",
             "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/backward"]
CLANG_LINK = ["-L/mnt/sda1/gccdev/install/lib64", "-lstdc++", "-lm"]
FLAGS = ["-std=c++20", "-O0"]

FEATURES = ['01-forward_list-operator_cmp', '02-forward_list-erase2',
            '03-multimap-contains', '04-multimap-erase_if',
            '05-unordered_multiset-contains', '06-unordered_multiset-erase_if',
            '07-unordered_multimap-contains', '08-unordered_multimap-erase_if',
            '09-stack-operator_cmp', '10-map-contains', '11-map-operator_cmp',
            '12-map-erase_if', '13-deque-erase2', '14-span-as_bytes',
            '15-span-dynamic_extent', '16-unordered_set-contains',
            '17-unordered_map-contains', '18-multimap-non_member',
            '19-multimap-swap2', '20-multimap-find']


def run_compiler(kind, src, outpath, sandbox, extra=()):
    env = dict(os.environ)
    env["LD_LIBRARY_PATH"] = RUNLIB
    env["HOME"] = os.path.join(sandbox, "home")
    env["TMPDIR"] = os.path.join(sandbox, "tmp")
    env.pop("FTLC_NOCACHE", None)
    if kind == "ftlc":
        env["FTLC_NOCACHE"] = "1"
        cmd = [FTLC] + list(extra) + FLAGS + [src, "-o", outpath]
    elif kind == "gcc":
        cmd = [GCC] + list(extra) + FLAGS + [src, "-o", outpath]
    else:
        cmd = [CLANG] + list(extra) + FLAGS + CLANG_INC + [src, "-o", outpath] + CLANG_LINK
    p = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=300)
    return p.returncode, p.stderr, " ".join(cmd)


def run_binary(path, sandbox):
    if not os.path.isfile(path) or not os.access(path, os.X_OK):
        return None, ""
    env = dict(os.environ)
    env["LD_LIBRARY_PATH"] = RUNLIB
    try:
        p = subprocess.run([path], capture_output=True, env=env, timeout=60)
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
    only = sys.argv[1:] or None
    for feat in FEATURES:
        if only and feat not in only:
            continue
        d = os.path.join(HERE, feat)
        cpps = sorted(f for f in os.listdir(d) if f.endswith(".cpp"))
        cpps = [c for c in cpps if c == "case.cpp"] + [c for c in cpps if c != "case.cpp"]
        lines = []
        cmdlines = []
        cmdlines.append("# three-way compile+run commands (all with %s, cwd = sandbox tmp)" % " ".join(FLAGS))
        cmdlines.append("# ftlc 0.5.5:  FTLC_NOCACHE=1 %s %s <src> -o <out>" % (FTLC, " ".join(FLAGS)))
        cmdlines.append("# gcc 16.2.0:  LD_LIBRARY_PATH=%s %s %s <src> -o <out>" % (RUNLIB, GCC, " ".join(FLAGS)))
        cmdlines.append("# clang 23.1.7: LD_LIBRARY_PATH=%s %s %s %s <src> -o <out> %s" % (RUNLIB, CLANG, " ".join(FLAGS), " ".join(CLANG_INC), " ".join(CLANG_LINK)))
        cmdlines.append("# run: LD_LIBRARY_PATH=%s <out>; echo $?" % RUNLIB)
        cmdlines.append("# wrapper for this feature: python3 ../run_batch.py %s" % feat)
        cmdlines.append("")
        for c in cpps:
            src = os.path.join(d, c)
            stem = c[:-4]
            res = {}
            for kind in ("ftlc", "gcc", "clang"):
                out = os.path.join(sandbox, "%s_%s_%s.out" % (feat, stem, kind))
                rc, err, cmd = run_compiler(kind, src, out, sandbox)
                rrc, rout = run_binary(out, sandbox)
                res[kind] = dict(cc=rc, err=err, run=rrc, out=rout, cmd=cmd)
                cmdlines.append("%s  # rc=%d" % (cmd, rc))
            lines.append("## %s" % c)
            for kind in ("gcc", "clang", "ftlc"):
                r = res[kind]
                lines.append("%-5s cc=%d run=%s stdout=%r md5=%s" % (
                    kind, r["cc"],
                    "n/a" if r["run"] is None else r["run"],
                    r["out"][:200],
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
