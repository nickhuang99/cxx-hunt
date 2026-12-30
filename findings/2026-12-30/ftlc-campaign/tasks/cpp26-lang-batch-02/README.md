# cpp26-lang-batch-02 — FTLC C++26 language feature pass (14 features)

Scope: rows 16-29 of `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/matrix/cpp26-lang-raw.tsv`
(= the 14 features in `../cpp26-lang-batch-02.features.txt`, cppreference `compiler_support/26.html`).

Toolchain (all runs `-std=c++26 -O0`, inside a `mktemp -d /tmp/ftlc-worker-*` sandbox with nested
HOME/TMPDIR and `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc` (source HEAD 04df8fc49ed8)
- g++ (GCC) 16.2.0 `/mnt/sda1/gccdev/install/bin/g++` (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating) + edge/negative companions (`edge_*.cpp`, `neg_*.cpp`, `min_*.cpp`),
`cmd.txt`, `result.txt`, `verdict.md`; DIFF features also have `issue-draft.md` and `dedup-search.txt`.
`batch-result.tsv` has the 14-row summary (`feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note`).

Verdicts: 5 × 支持 (03, 05, 12, 13 and 06/10/11/01/02/14/09/07 positives inside DIFF rows);
1 × 拒绝 (08 P2963R3: gcc 16.2.0 does not implement it either, ftlc==gcc, not a DIFF);
1 × ftlc-unsupported (04: ftlc refuses all module declarations — documented);
8 × DIFF (01 deleted-destructor use not diagnosed; 02 friend-list valid-rejected + friend-pack over-grant;
06 constexpr placement-new transparent-replaceability checks missing; 07 P0963R3 condition structured binding
not supported; 09 P3144R2 delete-on-incomplete accepted; 10 P1061R10 non-template pack accepted;
11 P2686R5 constexpr array binding rejected / non-constexpr accepted; 14 P2865R6 array-vs-array compare accepted).

Measured FTM (probe `-std=c++26 -dM -E -x c++ /dev/null`):
- `__cpp_deleted_function` 202403L: ftlc = gcc = clang (agree)
- `__cpp_variadic_friend` 202403L: gcc = clang, ftlc missing (#701 class)
- `__cpp_structured_bindings`: ftlc 201606L vs gcc/clang 202411L (#701 class)
- `__cpp_constexpr`: ftlc 201304L vs gcc/clang 202406L (#701 class)
- `__cpp_constexpr_exceptions`: gcc 202411L only; ftlc/clang missing
- `__cpp_constexpr_placement_new`: absent on all three
- `__cpp_fold_expressions` 201603L: all three agree

Dedup: GitHub anonymous search API (repo:rysana-os/ftlc), queries spaced 9 s, 2026-12-30; each DIFF folder has
`dedup-search.txt` (raw output kept in the session evidence dir).
