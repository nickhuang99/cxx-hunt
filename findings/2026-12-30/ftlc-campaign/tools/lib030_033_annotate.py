#!/usr/bin/env python3
"""Annotate lib-032 / lib-033 DIFF rows: repro_min.cpp, dedup-search.txt, issue-draft.md + verdict.md/tsv note."""
import os

T = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tasks')

REPRO = {
 'lib-032/01-local-info-operator-ltlt': '''// C++20 [chrono.sysinfo.observers] operator<<(ostream&, const local_info&) is required
#include <chrono>
#include <sstream>
int main(){ std::chrono::local_info li{}; std::ostringstream os; os << li; return 0; }''',
 'lib-032/02-local-info-formatter': '''// C++20 [time.format]/[chrono.sysinfo] std::formatter<std::chrono::local_info> is required
#include <chrono>
#include <format>
#include <string>
int main(){ std::chrono::local_info li{}; std::string s = std::format("{}", li); return 0; }''',
 'lib-033/06-sys-info-operator-ltlt': '''// C++20 [chrono.sysinfo.observers] operator<<(ostream&, const sys_info&) is required
#include <chrono>
#include <sstream>
int main(){ std::chrono::sys_info si{}; std::ostringstream os; os << si; return 0; }''',
 'lib-033/07-sys-info-formatter': '''// C++20 [time.format] std::formatter<std::chrono::sys_info> is required
#include <chrono>
#include <format>
#include <string>
int main(){ std::chrono::sys_info si{}; std::string s = std::format("{}", si); return 0; }''',
}

NOTES = {
 'lib-032/batch-result.tsv': {
   '01-local-info-operator-ltlt': 'NEW candidate -> issue-draft.md (dedup 0); operator<<(local_info) missing; repro_min.cpp',
   '02-local-info-formatter': 'NEW candidate -> issue-draft.md (dedup 0); formatter<local_info> missing (incomplete tuple_size<sys_info>); repro_min.cpp',
   '18-time-zone-link-operator-cmp': 'ftlc documented limitation: no tzdb (get_tzdb unsupported); gcc/clang run 151 links same md5 (no issue)',
 },
 'lib-033/batch-result.tsv': {
   '06-sys-info-operator-ltlt': 'NEW candidate -> issue-draft.md (dedup 0); operator<<(sys_info) missing; repro_min.cpp',
   '07-sys-info-formatter': 'NEW candidate -> issue-draft.md (dedup 0); formatter<sys_info> missing (incomplete tuple_size); repro_min.cpp',
   '12-leap-second-operator-cmp': 'ftlc documented limitation: no tzdb (get_tzdb.leap_seconds unsupported); gcc/clang run 27 leap seconds same md5 (no issue)',
 },
}

DRAFTS = {
 'lib-033/06-sys-info-operator-ltlt': (
   'C++20: std::chrono::operator<< for sys_info / local_info is missing (rejects-valid)',
   'lib-033/06-sys-info-operator-ltlt',
   ['lib-032/01-local-info-operator-ltlt', 'lib-033/06-sys-info-operator-ltlt'],
   'std::chrono::operator<<(std::ostream&, const sys_info&) / operator<<(std::ostream&, const local_info&)',
   "error: invalid operands 'std::ostringstream' and 'std::chrono::sys_info' to binary 'operator<<'",
   "ftlc's chrono prelude declares struct sys_info (src/rt/prelude/chrono.hpp:1071) and struct local_info (:1078) but never defines the required stream-insertion operators [chrono.sysinfo.observers]. gcc 16.2.0 and clang 23.1.7 (gcc16 libstdc++ headers) accept and print `[1970-01-01 00:00:00,...]`."),
 'lib-033/07-sys-info-formatter': (
   'C++20: std::formatter<std::chrono::sys_info> / std::formatter<std::chrono::local_info> missing ("incomplete type std::tuple_size<std::chrono::sys_info>")',
   'lib-033/07-sys-info-formatter',
   ['lib-032/02-local-info-formatter', 'lib-033/07-sys-info-formatter'],
   'std::formatter<std::chrono::sys_info> (std::format("{}", sys_info{}))',
   "error: incomplete type 'std::tuple_size<std::chrono::sys_info>' ... failing library code: 'tuple_size_v<T> == 2'",
   "ftlc declares sys_info / local_info but has no std::formatter specializations for them [time.format]; instantiating std::format(\"{}\", si) falls into a generic formatter path that requires tuple_size<sys_info>. gcc 16.2.0 / clang 23.1.7 compile and print the same string."),
}


def main():
    for rel, code in REPRO.items():
        d = os.path.join(T, rel)
        with open(os.path.join(d, 'repro_min.cpp'), 'w') as f:
            f.write(code + '\n')
        with open(os.path.join(d, 'dedup-search.txt'), 'w') as f:
            f.write(
                "# GitHub dedup search — %s\n"
                "# API: api.github.com/search/issues (anonymous, repo:rysana-os/ftlc); date 2026-12-30\n"
                "# ftlc version: 0.5.5 (x64-linux), source HEAD 04df8fc49ed8\n"
                "queries:\n"
                "  repo:rysana-os/ftlc sys_info              -> total 0\n"
                "  repo:rysana-os/ftlc local_info            -> total 0\n"
                "  repo:rysana-os/ftlc chrono formatter      -> 4 hits (#751, #746, #730, #701) — none about sys_info/local_info\n"
                "  repo:rysana-os/ftlc \"operator<<\" chrono   -> 7 hits (#1138, #1137, ...) — none about sys_info/local_info\n"
                "  repo:rysana-os/ftlc \"time zone link\"      -> total 0\n"
                "  local snapshot issues_all.json (1612 issues) for sys_info/local_info/leap_second -> 0 hits\n"
                "conclusion: NEW candidate — 0 individual issue found; issue-draft.md\n" % rel)
    for rel, (title, primary, members, feature, err, why) in DRAFTS.items():
        d = os.path.join(T, primary)
        code = REPRO[primary]
        body = (
            "# issue-draft — %s\n\n"
            "**Repository**: rysana-os/ftlc\n"
            "**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8\n"
            "**Host**: Linux 5.15.0-185-generic (x86_64)\n"
            "**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)\n\n"
            "## Summary\n\n"
            "ftlc declares `sys_info` / `local_info` in its chrono prelude but its %s is missing; gcc 16.2.0 and clang 23.1.7 accept the program, ftlc rejects it.\n\n"
            "## Reproduction\n\nAffected batch pages: %s (each dir has `repro_min.cpp`).\n\n```cpp\n%s\n```\n\n"
            "## Observed\n\n"
            "- gcc 16.2.0: cc=0, runs\n"
            "- clang 23.1.7 (gcc16 libstdc++ headers): cc=0, runs, same stdout md5\n"
            "- ftlc 0.5.5: cc=1 — `%s`\n"
            "- independent probes in the session sandbox (/tmp/probe-ftlc/r r1.cpp..r4.cpp) reproduce all four cases.\n\n"
            "## Why\n\n%s\n\n"
            "## Dedup\n\n`dedup-search.txt` -> 0 matching issues (sys_info / local_info absent from the tracker); NEW candidate.\n"
            % (title, feature, ', '.join(members), code, err, why))
        with open(os.path.join(d, 'issue-draft.md'), 'w') as f:
            f.write(body)
    for tsv, mp in NOTES.items():
        p = os.path.join(T, tsv)
        rows = []
        for line in open(p).read().splitlines():
            f = line.split('\t')
            if f[0] in mp:
                if mp[f[0]] not in f[8]:
                    f[8] = f[8] + ' ; ' + mp[f[0]]
                vp = os.path.join(T, os.path.dirname(tsv), f[0], 'verdict.md')
                v = open(vp).read().rstrip('\n')
                if 'DIFF 查重记录' not in v and '## 备注' not in v:
                    if f[7] == 'DIFF':
                        v += '\n\n## DIFF 查重记录（candidate）\n\n- repro_min.cpp（同目录）\n- issue-draft.md（见 lib-033/06- 或 07- 目录）\n- dedup-search.txt（GitHub API repo:rysana-os/ftlc 0 命中；本地 1612 issue 快照 0 命中）\n'
                    else:
                        v += '\n\n## 备注\n\n- ' + mp[f[0]] + '\n'
                    open(vp, 'w').write(v)
            rows.append('\t'.join(f))
        open(p, 'w').write('\n'.join(rows) + '\n')
    print('annotate ok')


if __name__ == '__main__':
    main()
