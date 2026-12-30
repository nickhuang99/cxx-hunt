# cpp14-lang-batch-01 — FTLC C++14 language feature pass (12 features)

Scope: the 12 C++14 language features of `matrix/cpp14-lang-raw.tsv` (source: local cppreference
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/14.html`; ISO draft mirror
`/mnt/sda3/diabloforum/cxx-2026-12-02/`).

Toolchain (every run `-std=c++14 -O0`, inside a `mktemp -d /tmp/ftlc-c14-*` sandbox with nested
HOME/TMPDIR and `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc` (source HEAD 04df8fc49ed8)
- g++ (GCC) 16.2.0 `/mnt/sda1/gccdev/install/bin/g++` (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating) + companions `neg_*.cpp` / `min_*.cpp` / `probe_*.cpp`,
`cmd.txt`, `result.txt` (matrix + md5 + first diagnostics), `verdict.md`; DIFF features also carry
`dedup-search.txt` and `issue-draft.md`. `batch-result.tsv` is the 12-row, 9-column summary
(feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note).

Verdicts: 6 × 支持 (01, 03, 04, 05, 06, 07); 6 × DIFF (02, 08, 09, 10, 11, 12). 0 拒绝, 0 ftlc-unsupported.

DIFF one-liners (all "ftlc accepts what gcc=clang reject" except 09):
- 02 binary-literals — `0b` with no digits accepted (warning only).
- 08 aggregate-nsdmi — brace-init of a class with a base class or private member accepted (not an aggregate in C++14); also ftlc `std::is_aggregate<D>`=1 at c++14.
- 09 omitting-memory-allocations — `std::allocator<T>::construct`/`destroy` missing from ftlc's embedded std mirror (gcc=clang accept the valid C++14 code; ftlc rejects).
- 10 deprecated-attribute — `[[deprecated(1)]]` and `[[deprecated("a","b")]]` accepted (no argument constraint).
- 11 sized-deallocation — class-specific `operator delete(void*, char)` accepted at the delete site.
- 12 digit-separators — separator immediately after `0x`/`0b` accepted (warning only; 0x'1F → 31, 0b'1010 → 10).

Feature-test macros at `-std=c++14`: `__cpp_binary_literals`, `__cpp_decltype_auto`, `__cpp_init_captures`,
`__cpp_generic_lambdas`, `__cpp_variable_templates`, `__cpp_constexpr`, `__cpp_aggregate_nsdmi`,
`__cpp_sized_deallocation`, `__cpp_digit_separators` all match gcc/clang (201304L/201309L);
`__has_cpp_attribute(deprecated)` = 201309 on all three. Known #701 is not touched by this batch.
ftlc's `__cplusplus` reports 202302L even under `-std=c++14` (known by-design, not a new issue).

Dedup: GitHub search API (repo:rysana-os/ftlc and author:nickhuang99) run 2026-12-30; per-feature
queries and hit lists in each DIFF folder's `dedup-search.txt`; no duplicate of the six DIFF defects.
