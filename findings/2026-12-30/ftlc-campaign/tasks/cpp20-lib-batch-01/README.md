# cpp20-lib-batch-01 — FTLC C++20 库特性三相实测（20 条）

**Batch**: cpp20-lib-batch-01（cpp20-lib-raw.tsv 前 20 条），`-std=c++20 -O0`
**Environment**: ftlc 0.5.5 (x64-linux, rev 04df8fc49ed8) | gcc 16.2.0 | clang 23.1.7 | Linux 5.15.0-185-generic
**Sandbox**: `mktemp -d /tmp/ftlc-worker-XXXXXX`, HOME/TMPDIR inside it, `FTLC_NOCACHE=1`, `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
**clang flags**: `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`

## Result summary (batch-result.tsv, 20 rows, no header, 9 columns)
`feature_id	feature	paper	gcc_cc	clang_cc	ftlc_cc	run_same	verdict	note`

| verdict | count | ids |
|---|---|---|
| 支持 | 13 | 02,04,05,07,08,10,11,12,13,14,17,18,19 (13 rows) |
| DIFF | 6 | 01,03,06,09,15,20 — each has min repro + dedup-search.txt + issue-draft.md |
| ftlc-unsupported | 1 | 16 (time-zone half: ftlc aborts at run time with "FTLC does not support time zones other than UTC") |

## Per-feature folders
Each of the 20 folders holds `case.cpp`, `cmd.txt`, `result.txt`, `verdict.md`; extra minimal repros (`min_*.cpp` / `probe_*.cpp`) sit beside `case.cpp` and are included in `cmd.txt`/`result.txt`. DIFF folders add `issue-draft.md` + `dedup-search.txt`.

## Notes / caveats
- clang 23.1.7 is pointed at the host libstdc++ 11 headers (per batch brief); features missing in those headers (make_shared<T[]>, atomic<shared_ptr>, locate_zone) fail on clang only — recorded as clang-header limitation, not DIFF.
- FTM differences (e.g. `__cpp_lib_concepts` gcc=202207L vs ftlc=clang=202002L; `__cpp_lib_shared_ptr_arrays` absent/ftlc, `__cpp_lib_atomic_shared_ptr` absent on clang) belong to the known #701 family and are NOT filed.
- All DIFF candidates were deduped against the local 1274-issue snapshot (findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json) and the GitHub search API on both routes (`repo:rysana-os/ftlc`, `repo:rysana-os/ftlc author:nickhuang99`): no duplicates found; issue drafts are for HP review.
