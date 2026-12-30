# cpp14-lib-batch-01 — FTLC C++14 library feature pass (13 features)

Scope: `tasks/cpp14-lib-batch-01.features.txt` (13 features — the first 13 library rows of
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/14.html`; local raw TSV
`matrix/cpp14-lib-raw.tsv`).

Toolchain (all runs `-std=c++14 -O0`, inside a `mktemp -d /tmp/ftlc-worker-*` sandbox with nested
HOME/TMPDIR and `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc`
- g++ 16.2.0 `/mnt/sda1/gccdev/install/bin/g++` (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating), `cmd.txt`, `result.txt`, `verdict.md`;
DIFF features also carry probe/min repro `.cpp`, `issue-draft.md`, `dedup-search.txt`.

## Verdict summary (13 rows in batch-result.tsv)

| verdict | count | features |
|---|---|---|
| 支持 | 7 | 04 constexpr chrono, 07 integral_constant, 08 UDL chrono+string, 09 null forward iterators, 10 quoted, 11 make_unique, 12 heterogeneous lookup |
| DIFF | 6 | 01 constexpr complex, 02 transparent operator functors, 03 result_of/SFINAE, 05 constexpr array, 06 constexpr il/utility/tuple, 13 integer_sequence |

All 13 `case.cpp` compile (cc=0) and run (run=0) with byte-identical stdout on all three compilers.

### DIFF breakdown

- **New candidates (issue-draft.md, dedup 0 hits, HP to review)**:
  - 05 — `constexpr std::array::at(5)` out of range accepted at compile time in a constexpr context, then aborts at run time (rc=-6); gcc=clang reject. Same class as open #1303 (std::string OOB), different container.
  - 01 — constexpr non-member `std::complex` operators (`a+b`, `-a`, `a*b`, `a==b`) accepted under `-std=c++14`; constexpr only since C++20 P0415R1.
  - 02 — class template argument deduction `std::less l;` accepted under `-std=c++14` (C++17 feature).
  - 13 — `std::tuple_size<std::make_index_sequence<4>>` accepted under `-std=c++14` (C++26 [intseq.binding] specialization).
  - (01/02/13 are `-std` mode leaks: `docs/differences.md` says every `-std=c++<26` compiles C++23; same shape as open #1233.)
- **Known (no new issue)**:
  - 03 — missing-member type inside a `static_assert` condition not diagnosed (ftlc cc=0) → known **#410** (parse_decls.cpp:2350 `static_assertion()` parses inside `softly`).
  - 06 — `static_assert` over a constexpr `std::initializer_list` iterators emits `-Wstatic-assert-unchecked` and passes → known **#888** (+ #410/#925/#1223).

### FTM notes (#701-class only, not re-filed)

- ftlc defines `__cpp_lib_constexpr_complex` 201711L, `__cpp_lib_constexpr_utility` 201811L, `__cpp_lib_constexpr_tuple` 201811L (gcc/clang don't in c++14).
- ftlc is MISSING `__cpp_lib_chrono_udls`, `__cpp_lib_string_udls`, `__cpp_lib_null_iterators` (features themselves work).
- Matching: `__cpp_lib_transparent_operators` 201510L, `__cpp_lib_result_of_sfinae` 201210L, `__cpp_lib_integral_constant_callable` 201304L, `__cpp_lib_quoted_string_io` 201304L, `__cpp_lib_make_unique` 201304L, `__cpp_lib_integer_sequence` 201304L.

### Non-DIFF observations

- 08 probe: direct call `operator""h(4)` is ambiguous on ftlc (two candidates unsigned long long / long double, int→both is a conversion) while gcc/clang accept it because libstdc++ implements the integer form as a `template<char...>` literal-operator template. The standard synopsis ([time.duration.literals], time.syn) has only `operator""h(unsigned long long)` and `operator""h(long double)` → the int call is genuinely ambiguous per the standard; ftlc is conforming, libstdc++ is the outlier. Literal syntax `2h`/`1.5s` works identically on all three. Recorded in `08-udl-chrono-string/probe_chrono_literal_direct_call.cpp`, not a DIFF.
- 11: `std::make_unique<T[]>()` (no argument, C++20 P0674R1) is rejected by all three under `-std=c++14`.
- 02: mixed pointer comparison `std::less<>{}(int*, double*)` is rejected by all three (common_type fails).
- raw GitHub query logs: `dedup_q.txt`, `dedup2.txt` in this directory; per-feature digests in `*/dedup-search.txt`.
