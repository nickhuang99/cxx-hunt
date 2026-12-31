#!/usr/bin/env python3
"""wave-2 seg 2/8 (lib-113..lib-124) three-way runner: ftlc 0.5.9 official / gcc 16.2.0 / clang 22.1.8.

Usage: python3 run_batch.py <batch-dir> [--jobs N] [slug ...]
Reads <batch-dir>/features.py -> STD, FEATURES = [{slug, feature, paper, page, code, note?}]
Writes <batch-dir>/<slug>/{case.cpp,cmd.txt,result.txt,verdict.md} and
<batch-dir>/batch-result.tsv (9 columns x 20 rows, no header).
Per-case extra flags: first line '// FLAGS: -lm' of the code.
"""
import hashlib, json, os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

FTLC = "/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux"
GCC = "/mnt/sda1/gccdev/install/bin/g++"
CLANG = "/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++"
RUNLIB = "/mnt/sda1/gccdev/install/lib64"
CLANG_INC = ["-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0",
             "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu",
             "-isystem", "/mnt/sda1/gccdev/install/include/c++/16.2.0/backward"]
CLANG_LINK = ["-L/mnt/sda1/gccdev/install/lib64", "-lstdc++", "-lm"]
UNSUPPORTED_MARKERS = ("does not support", "not supported", "unsupported", "file not found")
MIRROR = "/mnt/sda3/diabloforum/cpp-20250209/en/cpp/"


def first_error(err):
    for line in err.splitlines():
        if "error" in line.lower():
            return line.strip()[:240]
    return (err.strip().splitlines() or [""])[0][:240]


def run_one(kind, std, src, out, sandbox, link=()):
    env = dict(os.environ)
    env["LD_LIBRARY_PATH"] = RUNLIB
    env["HOME"] = os.path.join(sandbox, "home")
    env["TMPDIR"] = os.path.join(sandbox, "tmp")
    env.pop("FTLC_NOCACHE", None)
    flags = ["-std=" + std, "-O0"]
    if kind == "ftlc":
        env["FTLC_NOCACHE"] = "1"
        cmd = [FTLC] + flags + [src, "-o", out] + list(link)
    elif kind == "gcc":
        cmd = [GCC] + flags + [src, "-o", out] + list(link)
    else:
        cmd = [CLANG] + flags + ["-nostdinc++"] + CLANG_INC + [src, "-o", out] + CLANG_LINK + list(link)
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=240)
        cc, err = p.returncode, p.stderr
    except Exception as e:  # noqa
        cc, err = -1, str(e)
    run, rout = None, ""
    if cc == 0 and os.path.isfile(out):
        try:
            q = subprocess.run([out], capture_output=True, env=env, timeout=60, cwd=os.path.join(sandbox, "run"))
            run, rout = q.returncode, q.stdout.decode("utf-8", "replace")
        except Exception as e:  # noqa
            run, rout = -1, "RUN-ERROR %s" % e
    return dict(cc=cc, err=err, run=run, out=rout, cmd=" ".join(cmd))


def classify(res):
    g, c, f = res["gcc"], res["clang"], res["ftlc"]
    ok = lambda r: r["cc"] == 0 and r["run"] == 0
    if ok(g) and ok(c) and ok(f):
        if g["out"] == c["out"] == f["out"]:
            return "支持", True
        return "DIFF", False
    if ok(g) and ok(c) and not ok(f):
        low = f["err"].lower()
        if any(m in low for m in UNSUPPORTED_MARKERS):
            return "ftlc-unsupported", False
        return "DIFF", False
    if not ok(g) and not ok(c):
        if not ok(f):
            return "拒绝", True
        return "DIFF", False
    return "DIFF", False


def main():
    batch_dir = os.path.abspath(sys.argv[1])
    jobs = 8
    args = sys.argv[2:]
    if "--jobs" in args:
        i = args.index("--jobs")
        jobs = int(args[i + 1])
        args = args[:i] + args[i + 2:]
    report = "--report" in args
    args = [a for a in args if a != "--report"]
    only = set(args) or None
    ns = {}
    exec(open(os.path.join(batch_dir, "features.py")).read(), ns)
    FEATS = ns["FEATURES"]
    std = ns.get("STD", "c++23")
    batch_id = os.path.basename(batch_dir)
    sandbox = tempfile.mkdtemp(prefix="ftlc-lib-%s-" % batch_id, dir="/tmp")
    for sub in ("home", "tmp", "run"):
        os.makedirs(os.path.join(sandbox, sub), exist_ok=True)
    feats = [f for f in FEATS if not only or f["slug"] in only]

    saved = {}
    if report:
        rj0 = os.path.join(batch_dir, "results.json")
        saved = json.load(open(rj0)) if os.path.exists(rj0) else {}

    def do(f):
        d = os.path.join(batch_dir, f["slug"])
        os.makedirs(d, exist_ok=True)
        src = os.path.join(d, "case.cpp")
        code = f["code"].strip() + "\n"
        if not (report and f["slug"] in saved):
            with open(src, "w") as fh:
                fh.write(code)
        link = ()
        first = code.splitlines()[0] if code else ""
        if first.startswith("// FLAGS:"):
            link = tuple(first.split(":", 1)[1].split())
        res = {}
        if report and f["slug"] in saved:
            for kind in ("gcc", "clang", "ftlc"):
                res[kind] = dict(saved[f["slug"]][kind])
            f["_res"] = res
            return f
        for kind in ("gcc", "clang", "ftlc"):
            out = os.path.join(sandbox, "%s_%s.out" % (f["slug"], kind))
            res[kind] = run_one(kind, std, src, out, sandbox, link)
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
        d = os.path.join(batch_dir, f["slug"])
        md5 = {k: (hashlib.md5(res[k]["out"].encode()).hexdigest()[:12] if res[k]["out"] else "-") for k in res}
        note = f.get("note", "")
        page = f.get("page", "")
        rl = ["# %s -- three-way results" % f["slug"],
              "env: ftlc 0.5.9 (x64-linux official) / g++ (GCC) 16.2.0 / clang 22.1.8 ; uname -sr: Linux 5.15.0-185-generic",
              "mode: -std=%s -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)" % std,
              "",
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
              "# ftlc 0.5.9 official (FTLC_NOCACHE=1)"]
        for k in ("ftlc", "gcc", "clang"):
            cl.append("%s  # cc=%s run=%s" % (res[k]["cmd"], res[k]["cc"], res[k]["run"]))
        cl.append("# run: LD_LIBRARY_PATH=%s <out>; echo $?" % RUNLIB)
        open(os.path.join(d, "cmd.txt"), "w").write("\n".join(cl) + "\n")
        v = ["# %s - %s" % (f["slug"], f["feature"]),
             "",
             "**判定：%s**" % verdict,
             "",
             "- **feature**：%s（%s）" % (f["feature"], f.get("paper", "")),
             "- **page**：cppreference `en/cpp/%s.html`；本地镜像 `%s.html`%s" % (page, MIRROR + page, "（页面镜像不存在）" if f.get("page_missing") else ""),
             "- **标准**：-std=%s -O0" % std,
             "",
             "| 编译器 | cc | run | stdout md5(12) | stdout |",
             "|---|---|---|---|---|"]
        for k in ("gcc", "clang", "ftlc"):
            r = res[k]
            v.append("| %s | %s | %s | %s | `%s` |" % (k, r["cc"], r["run"], md5[k], r["out"][:120].replace("\n", "\\n").replace("`", "'")))
        for k in ("gcc", "clang", "ftlc"):
            if res[k]["cc"] != 0:
                v.append("- %s error: `%s`" % (k, first_error(res[k]["err"]).replace("`", "'")))
        v.append("- **三方同输出**：%s" % ("true" if same else "false"))
        if verdict == "DIFF":
            v.append("- **DIFF 证据**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（同目录）")
        if note:
            v.append("- **备注**：%s" % note)
        v.append("- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 %s。" % sandbox)
        open(os.path.join(d, "verdict.md"), "w").write("\n".join(v) + "\n")
        auto_note = "3-way " + ("cc=0 run=%s md5 %s identical" % (res["gcc"]["run"], md5["gcc"]) if verdict == "支持" else
                                "gcc_cc=%s clang_cc=%s ftlc_cc=%s" % (res["gcc"]["cc"], res["clang"]["cc"], res["ftlc"]["cc"]))
        full_note = auto_note + ((" ; " + note) if note else "")
        rows.append("\t".join([str(i), f["feature"], f.get("paper", ""), str(res["gcc"]["cc"]), str(res["clang"]["cc"]),
                               str(res["ftlc"]["cc"]), "true" if same else "false", verdict, full_note]))

    rj = os.path.join(batch_dir, "results.json")
    data = json.load(open(rj)) if os.path.exists(rj) else {}
    for f in feats:
        if "_res" in f:
            res = f["_res"]
            data[f["slug"]] = {k: {"cc": res[k]["cc"], "run": res[k]["run"], "out": res[k]["out"],
                                   "err": first_error(res[k]["err"]), "cmd": res[k]["cmd"]} for k in res}
    json.dump(data, open(rj, "w"), indent=1)
    if not only:
        open(os.path.join(batch_dir, "batch-result.tsv"), "w").write("\n".join(rows) + "\n")
    print("batch %s: %d features; verdicts:" % (batch_id, len(rows)))
    from collections import Counter
    cnt = Counter(r.split("\t")[7] for r in rows)
    print("  " + ", ".join("%s=%d" % kv for kv in cnt.most_common()))
    for r in rows:
        p = r.split("\t")
        if p[7] in ("DIFF", "ftlc-unsupported", "拒绝"):
            print("  [%s] %s (%s)" % (p[7], p[0], p[1]))
    print("sandbox:", sandbox)


if __name__ == "__main__":
    main()
