# cpp17-lang-batch-04 — FTLC C++17 language feature pass (9 features)

Scope: `tasks/cpp17-lang-batch-04.tsv` (9 features from local cppreference
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/17.html`).

Toolchain (all runs `-std=c++17 -O0`, inside a `mktemp -d /tmp/ftlc-sandbox-*` sandbox with
nested HOME/TMPDIR and `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc`
- g++ (GCC) 16.2.0 `/mnt/sda1/gccdev/install/bin/g++` (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating) + boundary/negative companions
(`edge_*.cpp`, `neg_*.cpp`, `min_*.cpp`), `cmd.txt`, `result.txt`, `verdict.md`; DIFF features also
have `issue-draft.md`. `batch-result.tsv` has the 9-row summary.

Verdicts: 5 × 支持 (01, 02, 03, 04, 09); 4 × DIFF (05, 06, 07, 08 — all are "ill-formed program
accepted by ftlc, rejected by gcc=clang").
