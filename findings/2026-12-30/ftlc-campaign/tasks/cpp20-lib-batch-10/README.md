# cpp20-lib-batch-10 — C++20 algorithm since-cxx20 members (20 features)

- Three-way build: `-std=c++20 -O0` — ftlc 0.5.5 (FTLC_NOCACHE=1) / gcc 16.2.0 (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64) / clang 23.1.7 (-nostdinc++ -isystem GCC16 libstdc++ headers -lstdc++ -latomic).
- Each `<slug>/` has `case.cpp`, `cmd.txt`, `result.txt`, `verdict.md`; DIFF dirs add `repro_min*.cpp`, `dedup-search.txt`, `issue-draft.md`; extra probes `probe_*.cpp` / `neg_*.cpp` run in `extra-evidence.txt`.
- `batch-result.tsv`: 20 rows + header (9 columns: feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note).
- Summary: 17 支持 + 3 DIFF (02-shift, 03-lex_compare_three_way, 04-ranges-for_each where 04 = known #1097).
  - 02-shift: new issue candidate — C++23 `std::ranges::shift_left/right` leak into -std=c++20/17; also `std::shift_left` on const elements accepted.
  - 03-lex_compare_three_way: new issue candidate — bool comparator accepted despite [alg.three.way]/2 Mandates.
  - 04-ranges-for_each: known #1097 (move-only callable accepted), no new issue.
- FTM: `__cpp_lib_ranges` / `__cpp_lib_shift` value differences → known #701 (not re-filed).
- Reproduce all: `bash gen-results.sh <sandbox>`.
