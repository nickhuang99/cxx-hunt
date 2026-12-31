#!/usr/bin/env python3
"""Generate DIFF 3-piece materials (repro_min.cpp / dedup-search.txt / issue-draft.md)
for every DIFF row in a batch's batch-result.tsv.
Usage: mkdiff.py <batch-dir> [--local-snapshot PATH]
"""
import json, os, sys

SNAP = "/home/nick/.gopi/sessions/01a2c69f-8c6a-7471-ac1f-43c27ec1522e/issues_all.json"

# per-(batch, slug) dedup keywords + short title
META = {
    ("lib-120", "10-file-clock-formatter"): ("std::formatter<chrono::file_time> prints epoch-based 1970-01-01 instead of the file_clock epoch offset (gcc/clang print 2174-01-01)", ["file_time", "file_clock", "formatter"]),
    ("lib-120", "11-file-clock-operator-ltlt"): ("chrono::operator<<(file_time) prints epoch-based 1970-01-01 instead of the file_clock epoch offset", ["file_time", "file_clock", "operator<<"]),
    ("lib-120", "16-high-resolution-clock"): ("chrono::high_resolution_clock::is_steady is true in ftlc but false in gcc/clang (alias of system_clock per [time.clock], must not be steady if it has to_sys)", ["high_resolution_clock", "is_steady"]),
    ("lib-120", "18-local-info-formatter"): ("std::formatter<std::chrono::local_info> has a deleted copy constructor (cannot format local_info)", ["local_info", "formatter"]),
    ("lib-120", "19-local-info-operator-ltlt"): ("chrono::operator<<(local_info) is missing (rejects-valid)", ["local_info", "operator<<"]),
    ("lib-121", "19-sys-info-formatter"): ("std::formatter<std::chrono::sys_info> has a deleted copy constructor (cannot format sys_info)", ["sys_info", "formatter"]),
    ("lib-121", "20-sys-info-operator-ltlt"): ("chrono::operator<<(sys_info) is missing (rejects-valid)", ["sys_info", "operator<<"]),
}


def load_items():
    d = json.load(open(SNAP))
    if isinstance(d, dict):
        for k in ("items", "issues", "data"):
            if k in d:
                d = d[k]; break
        else:
            d = list(d.values())
    return [x for x in d if isinstance(x, dict)]


def main():
    bdir = os.path.abspath(sys.argv[1])
    bid = os.path.basename(bdir)
    tsv = os.path.join(bdir, "batch-result.tsv")
    rows = [l.rstrip("\n").split("\t") for l in open(tsv) if l.strip()]
    items = load_items()
    for r in rows:
        if len(r) < 8 or r[7] != "DIFF":
            continue
        idx = int(r[0])
        dirs = sorted(d for d in os.listdir(bdir) if d.startswith("%02d-" % idx) and os.path.isdir(os.path.join(bdir, d)))
        if not dirs:
            print("no dir for", bid, idx); continue
        d = os.path.join(bdir, dirs[0])
        page = r[1]
        # find slug key metadata by dir name
        title, qs = META.get((bid, dirs[0]), (page, [page.split("::")[-1].strip()]))
        res = open(os.path.join(d, "result.txt")).read()
        case = open(os.path.join(d, "case.cpp")).read()
        # repro_min.cpp = case.cpp with a header comment
        with open(os.path.join(d, "repro_min.cpp"), "w") as f:
            f.write("// minimal repro: %s (%s)  [std=%s]\n" % (page, r[2], "c++20" if "c++20" in res else "c++23"))
            f.write(case)
        # dedup
        lines = ["# dedup search — %s/%s (DIFF)" % (bid, dirs[0]),
                 "Local snapshot: %s (%d issues, 2026-12-31 read)" % (SNAP, len(items))]
        anyhit = []
        for q in qs:
            hits = []
            for it in items:
                t = ((it.get("title") or "") + " " + (it.get("body") or "")).lower()
                if q.lower() in t:
                    hits.append((it.get("number"), (it.get("title") or "")[:100]))
            lines.append("  Q %r -> %d hits%s" % (q, len(hits), (" : " + "; ".join("#%s %s" % h for h in hits[:6])) if hits else ""))
            anyhit += hits
        lines.append("=> %s" % ("related hits above — check before filing" if anyhit else "0 local-snapshot hits for this root cause — NEW candidate (HP must reproduce + re-search GitHub before filing)"))
        open(os.path.join(d, "dedup-search.txt"), "w").write("\n".join(lines) + "\n")
        errlines = [l for l in res.splitlines() if "err=" in l or l.startswith("run ") or l.startswith("compile:")]
        draft = ["# Issue draft (candidate — HP must reproduce before filing)", "",
                 "**Title**: C++20: %s — %s" % (page, title),
                 "**Version**: ftlc 0.5.9 (x64-linux official)  /  gcc 16.2.0  /  clang 22.1.8",
                 "**Flags**: -std=c++20 -O0 (FTLC_NOCACHE=1)", ""]
        draft += ["## Minimal repro (repro_min.cpp)", "", "```cpp", case.strip(), "```", ""]
        draft += ["## Observed (result.txt)", "", "```"] + errlines + ["```", ""]
        draft += ["## Dedup", "", "see dedup-search.txt", ""]
        open(os.path.join(d, "issue-draft.md"), "w").write("\n".join(draft) + "\n")
        print("wrote DIFF materials:", d)


if __name__ == "__main__":
    main()
