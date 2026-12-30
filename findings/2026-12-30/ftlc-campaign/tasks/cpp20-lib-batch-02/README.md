# cpp20-lib-batch-02 — FTLC C++20 library feature batch (20 features, cpp20-lib-raw lines 21–40)

Run: 2026-12-30, ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8), gcc 16.2.0, clang 23.1.7, all `-std=c++20 -O0`,
ftlc with `FTLC_NOCACHE=1`, in sandbox `/tmp/ftlc-worker-As2Rqr` (HOME/TMPDIR inside it).
Per-feature dirs hold `case.cpp`, `cmd.txt`, `result.txt`, `verdict.md`; DIFF dirs also `issue-draft.md`,
`dedup-search.txt`, `min/min.cpp` (+ `min_atomicref10.cpp`).
`batch-result.tsv` — 20 rows, 9 columns, no header:
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`.

## Verdicts (20)
- 支持: 19
- DIFF: 1 — `p0528r3-atomic-padding-cas` (`std::atomic<Padded>::compare_exchange_strong` compares padding bytes;
  gcc/clang `cas=1`, ftlc `cas=0`). New issue candidate (`issue-draft.md`); the related `std::atomic_ref` path is
  already covered by issue **#994** item 2 (same repro `min_atomicref10.cpp`), not re-filed.
- 拒绝 / ftlc-unsupported / not_run: 0

## Known #701 (FTM macro) notes — recorded 支持, not re-filed
- `p0898r3-concepts-library`: `__cpp_lib_concepts` 202002 (ftlc) vs 202207 (gcc/clang); all 14 concept checks identical.
- `p0318r1-unwrap_ref_decay`: `__cpp_lib_unwrap_ref` undefined in ftlc; std::unwrap_reference /
  unwrap_ref_decay behaviour identical (cppreference example verbatim).

## Harness notes
- `run3c20.sh` / `gen-results.sh` / `regen1.sh`: three-way matrix. clang 23.1.7 is pointed at the gcc 16.2.0
  libstdc++ headers (`-nostdinc++ -isystem .../include/c++/16.2.0 + x86_64-pc-linux-gnu + backward
  -L.../lib64 -lstdc++ -latomic`), because SANDBOX.md §4's `/usr/include/c++/11` headers lack C++20 library
  features and the padded-atomic CAS path; the c++/11-header reading is kept as the extra `clang11` column in
  `result.txt` (informational).
- P0528R3 min repro output: `min/min.cpp` (std::atomic) → ftlc `cas=0`, gcc/clang `cas=1`;
  `min_atomicref10.cpp` (std::atomic_ref, = #994 repro) → ftlc `0 3 4`, gcc/clang `1 5 6`.
