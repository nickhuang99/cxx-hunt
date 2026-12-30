# cpp14-lib-batch-04 — FTLC C++14 library feature pass (20 features)

Scope: `tasks/cpp14-lib-batch-04.features.txt` (20 features, tested in that exact order).
All runs `-std=c++14 -O0`, inside sandbox `/tmp/ftlc-b04-z5derg` (HOME/TMPDIR nested, `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux), source HEAD `04df8fc49ed8`
- g++ (GCC) 16.2.0 with `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 with `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11` and `-L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating), `cmd.txt`, `result.txt` (three-way case rows + probe rows), `verdict.md`.
Every folder also has negative probes (`neg_*.cpp`); DIFF folders additionally carry `min_*.cpp`, `issue-draft.md`, `dedup-search.txt`.

`batch-result.tsv` — 20 rows, 9 columns, no header:
`feature_id	feature	paper	gcc_cc	clang_cc	ftlc_cc	run_same	verdict	note`

## Verdicts (20)
- 支持: 14 — 01 SharedLockable, 02 SharedTimedLockable, 03 SharedTimedMutex, 04 variable template, 05 shared_timed_mutex,
  06 shared_lock, 08 chrono::duration, 10 begin/cbegin, 12 end/cend, 14 is_final, 15 std::literals, 17 SharedMutex,
  18 TimedLockable, 20 quoted
- DIFF declarations: 6 rows — 07, 09, 11, 13, 16, 19
  - **Not new bugs** — all six are known/documented, none re-filed:
    - 09 / 11 / 13 — `rbegin/rend/make_reverse_iterator` return ftlc's private `__ftl_rev<T>` instead of
      `std::reverse_iterator<It>` → **known #32** (closed; jrysana 2026-12-30 comment: fixed in 0.5.6; still in the tested 0.5.5).
      Probe with `/mnt/sda2/clangdev/ftlc/versions/056-stage1-ftlc` (0.5.6 stage1): min repros cc=0 (fixed).
      docs/differences.md:87.
    - 07 / 16 — std-mode leak (`std::shared_mutex` accepted under `-std=c++14`; `__cplusplus` always `202302L`) →
      documented by design (docs/differences.md:33-35, closed #16, std-mode family #1329/#1330/#1332/#1233).
    - 19 — `std::reverse_iterator<NotIter>` accepted for a non-iterator type → known **#421** (lazy template validation, open).
- 拒绝 / ftlc-unsupported / not_run: 0

All 20 `case.cpp` compile and run on all three (cc=0, run=0); 14 match stdout md5 three-way, 6 differ only in the
DIFF fields noted above (behaviour values identical).

## Known #701 / FTM notes (not re-filed)
ftlc `-std=c++14 -dM -E`: `__cpp_lib_shared_timed_mutex`, `__cpp_lib_make_reverse_iterator`, `__cpp_lib_is_final`(present 201402L),
`__cpp_lib_chrono_udls`, `__cpp_lib_string_udls` absent; `__cpp_lib_chrono` = 201907L (C++20 value); `__cpp_lib_quoted_string_io`
201304L, `__cpp_lib_complex_udls` 201309L, `__cpp_lib_is_null_pointer` 201309L, `__cpp_sized_deallocation` 201309L present.
All FTM deltas are #701-family (feature-test macros) → no new issue.

## Harness notes
- `cmd.txt` in each dir: three-way command used.
- `sed` note: `result.txt` probe rows come from `mx.sh` (three-way compile rc, run rc, md5, 200-char stdout prefix, first error line).
- Non-DIFF observations: `neg_shared_mutex_cxx17.cpp` is the only probe where ftlc accepts ill-formed C++14 (documented std-mode);
  all other negative probes are rejected by all three.
