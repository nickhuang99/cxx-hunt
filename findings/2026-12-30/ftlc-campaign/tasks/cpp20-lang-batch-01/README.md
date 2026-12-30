# cpp20-lang-batch-01 — FTLC C++20 language feature pass (18 features)

Scope: the first 18 rows of `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/matrix/cpp20-lang-raw.tsv`
(cppreference `compiler_support/20.html` rows).

Toolchain (all runs `-std=c++20 -O0`, inside a `mktemp -d /tmp/ftlc-worker-*` sandbox with nested
HOME/TMPDIR and `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc` (source HEAD 04df8fc49ed8)
- g++ (GCC) 16.2.0 `/mnt/sda1/gccdev/install/bin/g++` (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating) + boundary/negative companions
(`neg_*.cpp`, `min_*.cpp`), `cmd.txt`, `result.txt`, `verdict.md`; DIFF features also have
`issue-draft.md` and `dedup-search.txt`. `batch-result.tsv` has the 18-row summary
(`feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note`).

Verdicts: 13 × 支持 (04, 05, 06, 07, 08, 09, 10, 11, 13, 15, 16, 17, 18);
5 × DIFF (01, 02, 03, 12, 14 — all are "ill-formed edge accepted by ftlc, rejected by gcc=clang").

FTM differences are the known #701 class (not re-reported): __cpp_concepts 201907L (gcc/clang 202002),
__cpp_generic_lambdas 201304L (gcc/clang 201707L), __cpp_constexpr_in_decltype undefined
(gcc/clang 201711L); __cpp_designated_initializers / __cpp_impl_three_way_comparison 201907L agree.
