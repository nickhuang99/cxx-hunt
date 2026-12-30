# cpp17-lib-batch-01 — FTLC C++17 library feature pass (14 features)

Scope: `tasks/cpp17-lib-batch-01.features.txt` (14 features from local cppreference
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/17.html` library table).

Toolchain (all runs `-std=c++17 -O0`, inside a `mktemp -d /tmp/ftlc-worker-*` sandbox with nested
HOME/TMPDIR and `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc`
- g++ 16.2.0 `/mnt/sda1/gccdev/install/bin/g++` (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`)
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating), `cmd.txt`, `result.txt`, `verdict.md`;
DIFF feature 08 also has `min_tuple_to_pair.cpp`, `neg_is_constructible.cpp`, `issue-draft.md`,
`dedup-search.txt`. `batch-result.tsv` has the 14-row summary.

Verdicts: 13 × 支持 (01–07, 09–14); 1 × DIFF (08-pair-tuple-n4387 — under `-std=c++17` ftlc accepts
`std::pair` construction from `std::tuple`, a C++23 P2321R2 addition that gcc=clang reject).
Two features (10 shared_mutex, 11 N4510) work but their feature-test macros
(`__cpp_lib_shared_mutex`, `__cpp_lib_incomplete_container_elements`) are absent from ftlc's `-dM`
output — known #701 family, recorded as note only, no new issue.
