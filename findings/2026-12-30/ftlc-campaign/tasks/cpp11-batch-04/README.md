# cpp11-batch-04 — FTLC C++11 language feature pass (10 features)

Scope: `tasks/cpp11-batch-04.features.txt` (10 C++11 language features from the local cppreference mirror
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/11.html`).

Toolchain (all runs `-std=c++11 -O0`, inside a `mktemp -d /tmp/ftlc-worker-*` sandbox with nested
HOME/TMPDIR and `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc` (source HEAD 04df8fc49ed8)
- g++ (GCC) 16.2.0 `/mnt/sda1/gccdev/install/bin/g++` (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating) + boundary/negative companions
(`edge_*.cpp`, `neg_*.cpp`, `min_*.cpp`), `cmd.txt`, `result.txt`, `verdict.md`; DIFF features also
have `issue-draft.md` + `dedup-search.txt`. `batch-result.tsv` has the 10-row summary
(feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note) — the rc columns are
for the shipped `case.cpp`; DIFFs are in the negative companion named in the note.

Verdicts: 8 × 支持 (01, 03, 04, 06, 07, 08, 09, 10); 2 × DIFF (02-nsdmi, 05-opaque-enum — both are
"ill-formed C++11 program accepted by ftlc, rejected by gcc=clang").
