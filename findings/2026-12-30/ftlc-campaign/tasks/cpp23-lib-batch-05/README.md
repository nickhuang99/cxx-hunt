# cpp23-lib-batch-05 — FTLC C++23 library DR features (20) three-way measured

Batch 05 of the C++23 library DR list (source: `cpp23-lib-batch-05.features.txt`).
Three-way: ftlc 0.5.5 (`FTLC_NOCACHE=1`) / gcc 16.2.0 / clang 23.1.7, `-std=c++23 -O0`.

## Result summary (20 features)
- 支持: 17
- DIFF: 3 — `p2393r1-integer-class-types`, `p2418r2-non-const-formattable`, `p2210r2-split-and-lazy-split`
- 拒绝 / ftlc-unsupported: 0
- not_run: 0

`batch-result.tsv` — 20 rows, 9 columns, no header:
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`

## Notes on the three-way harness
- `run3x.sh` runs ftlc 0.5.5, gcc 16.2.0, clang 23.1.7 (`-std=c++23 -O0`) in a private sandbox
  (`HOME`/`TMPDIR` inside it), and also a `clang_c++11hdr` column using SANDBOX.md §4's
  `/usr/include/c++/11` headers. That header set has no `<format>` (libstdc++ 11), so for the
  15 `<format>`/ranges pages the clang column used the gcc 16.2.0 headers
  (`-nostdinc++ -isystem .../include/c++/16.2.0 (+x86_64-pc-linux-gnu,+backward) -L.../lib64 -lstdc++`).
- Native locales: `locale -a` has `de_DE.UTF-8`, but ftlc throws
  `FTLC does not support named locales ("de_DE.UTF-8")` (`src/rt/prelude/core.hpp:341`);
  the P2372R3 page therefore checked locale-independent default vs `L` (with the custom
  numpunct facet) and recorded the known #734 difference (not re-reported).

## DIFF entries
| feature | minimal repro | dedup | draft |
|---|---|---|---|
| P2393R1 | `p2393r1-integer-class-types/repro_min.cpp` | `dedup-search.txt` | `issue-draft.md` |
| P2418R2 | `p2418r2-non-const-formattable/neg_nonconst_format.cpp` | `dedup-search.txt` | `issue-draft.md` |
| P2210R2 | `p2210r2-split-and-lazy-split/neg_split_char_pattern.cpp` | `dedup-search.txt` | `issue-draft.md` |

Per-feature dirs: `case.cpp`, `cmd.txt`, `result.txt`, `verdict.md`; negative probes `neg_*.cpp`
(or `repro_min.cpp`).

## Provenance
- worktree: this clone ground, branch master
- known #701 FTM differences: not re-reported (noted in verdict where relevant)
- known #734 (std::format ignores L option): noted on P2372R3, not re-reported
