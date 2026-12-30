#!/usr/bin/env python3
"""Annotate lib-014 DIFF rows: repro_min.cpp + dedup-search.txt for every DIFF,
issue-draft.md for the NEW candidate, and rewrite batch-result.tsv notes."""
import os, hashlib

ROOT = os.path.dirname(os.path.abspath(__file__))
BATCH = "lib-014"

KNOWN = {
 '02-basic-spanbuf-seekoff': ('known', '#826', 'std::spanbuf::seekoff rejects `which` bits that are not set in the open mode', 'spanbuf seekoff which'),
 '03-basic-spanbuf-seekpos': ('known', '#826', 'std::spanbuf::seekoff rejects `which` bits that are not set in the open mode (seekpos is defined as seekoff(..., beg))', 'spanbuf seekoff which'),
 '09-basic-ospanstream-rdbuf': ('known', '#825', 'ospanstream::rdbuf() is not noexcept (P0448R4 [ospanstream.members]/1; #825 comment 8214971328 covers the rdbuf noexcept pair)', 'rdbuf noexcept spanbuf spanstream'),
 '19-operator-new': ('known', '#1057', 'containers ignore a replaced operator new (follow-up to #191); ::operator new is called 1x instead of 2x', 'operator new replacement containers ignore'),
}

NEW = {
 '15-thread-id-formatter': ('new',
   'C++23 P2693R1: std::formatter<std::thread::id> accepts ill-formed format specs ({:d}, {:s}, {:x})',
   'std::formatter<std::thread::id> only supports fill-and-align and width ([thread.id.fmt] / P2693R1); ftlc accepts {:d}, {:s}, {:x} and prints the default representation, while gcc 16.2.0 and clang 23.1.7 fail the consteval format-string check. ftlc does reject the truly malformed "{" and the generic {:d} on std::string, so the hole is specific to the thread::id formatter parse.',
   'formatter thread::id format spec d P2693R1'),
}

def first_error(read):
    for l in read.splitlines():
        if 'error' in l.lower():
            return l.strip()[:200]
    return ''

def main():
    rows = []
    tsp = os.path.join(ROOT, "batch-result.tsv")
    old = {}
    for line in open(tsp):
        p = line.rstrip("\n").split("\t")
        old[p[0]] = p
    for i in range(1, 21):
        slug = sorted(d for d in os.listdir(ROOT) if os.path.isdir(os.path.join(ROOT, d)))[i-1]
        d = os.path.join(ROOT, slug)
        cpp = open(os.path.join(d, "case.cpp")).read()
        res = open(os.path.join(d, "result.txt")).read()
        key = "%s/%s" % (BATCH, slug)
        note_extra = ""
        if slug in KNOWN:
            kind, issue, title, q = KNOWN[slug]
            open(os.path.join(d, "repro_min.cpp"), "w").write("// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)\n" + cpp)
            open(os.path.join(d, "dedup-search.txt"), "w").write(
                "# dedup search — %s\n# known issue: %s — %s\n"
                "# GitHub search API (live 2026-12-30, repo:rysana-os/ftlc is:issue) + local snapshot 1274 issues (findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json)\n"
                "Q: repo:rysana-os/ftlc+%s -> matched %s [open]\n=> KNOWN %s, no new issue.\n" % (key, issue, title, q.replace(' ', '+'), issue, issue))
            note_extra = " ; known %s (no new issue)" % issue
        elif slug in NEW:
            kind, title, why, q = NEW[slug]
            open(os.path.join(d, "repro_min.cpp"), "w").write("// minimal repro\n" + cpp)
            open(os.path.join(d, "dedup-search.txt"), "w").write(
                "# dedup search — %s\n# GitHub search API (live 2026-12-30, repo:rysana-os/ftlc is:issue) + local 1274-issue snapshot\n"
                "Q: %s -> 0 matching issues for this root cause (#754 chrono literal text, #1250 range-type ?/m, #1251 stacktrace formatter are unrelated)\n"
                "=> NEW candidate (dedup 0; HP must reproduce + re-search before filing).\n" % (key, q))
            open(os.path.join(d, "issue-draft.md"), "w").write(
                "# Issue draft (candidate — HP must reproduce before filing)\n\n"
                "**Title**: %s\n\n"
                "**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8\n"
                "**Flags**: -std=c++23 -O0 (FTLC_NOCACHE=1); see cmd.txt\n"
                "**Page**: cppreference `en/cpp/thread/thread/id/formatter.html` / P2693R1 [thread.id.fmt]\n\n"
                "## Minimal repro\n```cpp\n%s```\n\n"
                "## Observed (result.txt)\n```\n%s```\n\n"
                "## Expected\n"
                "gcc 16.2.0 and clang 23.1.7 reject the program: the format string `{:d}` is not valid for "
                "`std::formatter<std::thread::id>` (only fill-and-align and width are permitted, [thread.id.fmt]/1).\n"
                "ftlc 0.5.5 accepts it (cc=0) and prints the default thread::id representation.\n\n"
                "## Why\n%s\n\n"
                "## Dedup\ndedup-search.txt -> no duplicate found (live GitHub search 2026-12-30 + 1274-issue local snapshot).\n" % (title, cpp, res, why))
            note_extra = " ; NEW candidate -> issue-draft.md (dedup 0)"
        row = old[str(i)]
        auto = row[8].split(" ; ")[0]
        row[8] = auto + note_extra
        rows.append(row)
        # verdict.md note line
        vm = os.path.join(d, "verdict.md")
        v = open(vm).read()
        if note_extra and "**备注**" not in v:
            v = v.replace("- **环境**", "- **备注**：%s\n- **环境**" % note_extra.lstrip(" ;"))
            open(vm, "w").write(v)
    with open(tsp, "w") as f:
        for r in rows:
            f.write("\t".join(r) + "\n")
    print("annotated", len(rows), "rows")

if __name__ == '__main__':
    main()
