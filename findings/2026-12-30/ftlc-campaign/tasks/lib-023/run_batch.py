#!/usr/bin/env python3
"""lib-023 three-way runner: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7, -std=c++20 -O0.

Reads <batch-dir>/features.py -> STD, FEATURES = [{slug, feature, paper, page, note?}]
and each <batch-dir>/<slug>/case.cpp; compiles+runs every case with all three
compilers inside a fresh sandbox (/tmp/ftlc-worker-XXXXXX, FTLC_NOCACHE=1), writes
<batch-dir>/<slug>/{cmd.txt,result.txt,verdict.md} and batch-result.tsv (9 columns x 20 rows, no header).

Usage: python3 run_batch.py [--jobs N] [slug ...]
"""
import hashlib, os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
FTLC = "/mnt/sda2/clangdev/ftlc/bin/ftlc"
GCC = "/mnt/sda1/gccdev/install/bin/g++"
CLANG = "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
RUNLIB = "/mnt/sda1/gccdev/install/lib64"
CLANG_INC = ["-nostdinc++", "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0",
             "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu",
             "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/backward"]
CLANG_LINK = ["-L/mnt/sda1/gccdev/install/lib64", "-lstdc++", "-lm"]
FLAGS = ["-std=c++20", "-O0"]
UNSUPPORTED_MARKERS = ("does not support", "not supported", "unsupported", "file not found")


def first_error(err):
    for line in err.splitlines():
        if "error" in line.lower():
            return line.strip()[:240]
    return (err.strip().splitlines() or [""])[0][:240]


def run_one(kind, src, out, sandbox, link=()):
    env = dict(os.environ)
    env["LD_LIBRARY_PATH"] = RUNLIB
    env["HOME"] = os.path.join(sandbox, "home")
    env["TMPDIR"] = os.path.join(sandbox, "tmp")
    env.pop("FTLC_NOCACHE", None)
    if kind == "ftlc":
        env["FTLC_NOCACHE"] = "1"
        cmd = [FTLC] + FLAGS + [src, "-o", out] + list(link)
    elif kind == "gcc":
        cmd = [GCC] + FLAGS + [src, "-o", out] + list(link)
    else:
        cmd = [CLANG] + FLAGS + CLANG_INC + [src, "-o", out] + CLANG_LINK + list(link)
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=300)
        cc, err = p.returncode, p.stderr
    except Exception as e:  # noqa
        cc, err = -1, str(e)
    run, rout = None, ""
    if cc == 0 and os.path.isfile(out):
        try:
            q = subprocess.run([out], capture_output=True, env=env, timeout=60,
                               cwd=os.path.join(sandbox, "run"))
            run, rout = q.returncode, q.stdout.decode("utf-8", "replace")
        except Exception as e:  # noqa
            run, rout = -1, "RUN-ERROR %s" % e
        # kill any core file written into the sandbox run dir
        for f in os.listdir(os.path.join(sandbox, "run")):
            try:
                os.remove(os.path.join(sandbox, "run", f))
            except OSError:
                pass
    return dict(cc=cc, err=err, run=run, out=rout, cmd=" ".join(cmd))


def classify(res):
    g, c, f = res["gcc"], res["clang"], res["ftlc"]
    if g["cc"] == 0 and c["cc"] == 0 and f["cc"] == 0:
        if g["out"] == c["out"] == f["out"] and g["run"] == 0 and c["run"] == 0 and f["run"] == 0:
            return "支持", True
        return "DIFF", False
    if g["cc"] == 0 and c["cc"] == 0 and f["cc"] != 0:
        low = f["err"].lower()
        if any(m in low for m in UNSUPPORTED_MARKERS):
            return "ftlc-unsupported", False
        return "DIFF", False
    if g["cc"] != 0 and c["cc"] != 0 and f["cc"] != 0:
        return "拒绝", True
    return "DIFF", False


def main():
    jobs = 8
    args = sys.argv[1:]
    if "--jobs" in args:
        i = args.index("--jobs")
        jobs = int(args[i + 1])
        args = args[:i] + args[i + 2:]
    only = set(args) or None
    ns = {}
    exec(open(os.path.join(HERE, "features.py")).read(), ns)
    FEATS = ns["FEATURES"]
    std = ns.get("STD", "c++20")
    batch_id = os.path.basename(HERE)
    sandbox = tempfile.mkdtemp(prefix="ftlc-lib-%s-" % batch_id, dir="/tmp")
    for sub in ("home", "tmp", "run"):
        os.makedirs(os.path.join(sandbox, sub), exist_ok=True)
    feats = [f for f in FEATS if not only or f["slug"] in only]

    def do(f):
        d = os.path.join(HERE, f["slug"])
        src = os.path.join(d, "case.cpp")
        res = {}
        for kind in ("gcc", "clang", "ftlc"):
            out = os.path.join(sandbox, "%s_%s.out" % (f["slug"], kind))
            res[kind] = run_one(kind, src, out, sandbox, f.get("link", ()))
        f["_res"] = res
        return f

    with ThreadPoolExecutor(max_workers=jobs) as ex:
        list(ex.map(do, feats))

    rows = []
    for i, f in enumerate(FEATS, 1):
        res = f.get("_res")
        if res is None:
            continue
        verdict, same = classify(res)
        if f.get("verdict_override"):
            verdict = f["verdict_override"]
        d = os.path.join(HERE, f["slug"])
        md5 = {k: (hashlib.md5(res[k]["out"].encode()).hexdigest()[:12] if res[k]["out"] else "-") for k in res}
        rl = ["# %s -- three-way results" % f["slug"],
              "env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic",
              "mode: -std=%s -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)" % std,
              "sandbox: %s" % sandbox, "",
              "-- case.cpp",
              "compile: gcc_cc=%s clang_cc=%s ftlc_cc=%s" % (res["gcc"]["cc"], res["clang"]["cc"], res["ftlc"]["cc"])]
        for k in ("gcc", "clang", "ftlc"):
            r = res[k]
            if r["cc"] == 0:
                rl.append("run %-5s rc=%s md5=%s out=%r" % (k, r["run"], md5[k], r["out"][:300]))
            else:
                rl.append("%-5s cc=%s err=%r" % (k, r["cc"], first_error(r["err"])))
        rl += ["", "verdict=%s" % verdict, ""]
        open(os.path.join(d, "result.txt"), "w").write("\n".join(rl))
        cl = ["# %s -- three-way compile+run commands (-std=%s -O0)" % (f["slug"], std),
              "# ftlc 0.5.5 (FTLC_NOCACHE=1); gcc 16.2.0 (LD_LIBRARY_PATH=%s); clang 23.1.7 (gcc16 headers + -lstdc++ -lm)" % RUNLIB,
              "# sandbox: %s" % sandbox]
        for k in ("ftlc", "gcc", "clang"):
            cl.append("%s  # rc=%s" % (res[k]["cmd"], res[k]["cc"]))
        cl.append("# run: LD_LIBRARY_PATH=%s <out>; echo $?" % RUNLIB)
        open(os.path.join(d, "cmd.txt"), "w").write("\n".join(cl) + "\n")
        note = f.get("note", "")
        page = f.get("page", "")
        v = ["# %s - %s" % (f["slug"], f["feature"]), "",
             "**判定：%s**" % verdict, "",
             "- **feature**：%s（%s）" % (f["feature"], f.get("paper", "")),
             "- **page**：cppreference `en/cpp/%s.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/%s.html`" % (page, page),
             "- **标准**：-std=%s -O0（三方一律）" % std, "",
             "| 编译器 | cc | run | stdout md5(12) | stdout |",
             "|---|---|---|---|---|"]
        for k in ("gcc", "clang", "ftlc"):
            r = res[k]
            v.append("| %s | %s | %s | %s | `%s` |" % (k, r["cc"], r["run"], md5[k],
                     (r["out"][:160].replace("\n", "\\n").replace("`", "'"))))
        for k in ("gcc", "clang", "ftlc"):
            if res[k]["cc"] != 0:
                v.append("- %s error: `%s`" % (k, first_error(res[k]["err"])))
        v.append("- **三方同输出**：%s" % ("true" if same else "false"))
        if verdict == "DIFF":
            v.append("- **DIFF 取证**：另见 `repro_min.cpp`（最小复现）、`dedup-search.txt`（GitHub 查重记录）、`issue-draft.md`（判定：是否 known #N / NEW 候选）。")
        if note:
            v.append("- **备注**：%s" % note)
        v.append("- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。")
        open(os.path.join(d, "verdict.md"), "w").write("\n".join(v) + "\n")

        auto_note = ("3-way cc=0 run=0 md5 %s identical" % md5["gcc"]) if verdict == "支持" else \
                    ("gcc_cc=%s clang_cc=%s ftlc_cc=%s" % (res["gcc"]["cc"], res["clang"]["cc"], res["ftlc"]["cc"]))
        full_note = auto_note + ((" ; " + note) if note else "")
        rows.append("\t".join([str(i), f["feature"], f.get("paper", ""), str(res["gcc"]["cc"]), str(res["clang"]["cc"]),
                               str(res["ftlc"]["cc"]), "true" if same else "false", verdict, full_note]))

    if not only:
        open(os.path.join(HERE, "batch-result.tsv"), "w").write("\n".join(rows) + "\n")
    from collections import Counter
    cnt = Counter(r.split("\t")[7] for r in rows)
    print("batch %s: %d features; verdicts: %s" % (batch_id, len(rows), ", ".join("%s=%d" % kv for kv in cnt.most_common())))
    print("sandbox:", sandbox)


if __name__ == "__main__":
    main()
