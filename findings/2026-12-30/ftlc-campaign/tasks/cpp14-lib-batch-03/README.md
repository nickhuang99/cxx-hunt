# cpp14-lib-batch-03 — FTLC C++14 library feature batch (20 features, utility: exchange / integer_sequence / N3421 functors)

Run 2026-12-30, ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8), gcc 16.2.0, clang 23.1.7, all `-std=c++14 -O0`,
ftlc with `FTLC_NOCACHE=1`, sandbox `/tmp/ftlc-b03-1634ge` (HOME/TMPDIR inside; all intermediates /tmp only).
Every feature dir holds `case.cpp`, `cmd.txt`, `result.txt` (three-way matrix + probe rows), `verdict.md`,
plus the probes used: `probe_member_typedefs.cpp` (18 functor dirs) and per-feature probes/min/.

`batch-result.tsv` — 20 rows, 9 columns, no header:
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`
(gcc_cc / clang_cc / ftlc_cc / run_same describe the batch `case.cpp` positive surface; the DIFF finding
lives in a probe and is spelled out in `note` and `verdict.md`.)

## Verdicts (20)
- 支持 (case.cpp identical 3 ways, no new ftlc defect): 2 — 01 exchange (DIFF probes = known #1304),
  02 integer_sequence (DIFF probe tuple_size = known #1332)
- DIFF (case.cpp identical 3 ways; probe finds ftlc != gcc=clang): 18 functor dirs
  - **New candidate (1 issue, same defect across 18 folders)**: typed `std::X<int>` functors lack the
    C++14 member typedefs (`first_argument_type` / `second_argument_type` / `result_type`;
    unary `argument_type` / `result_type`) — gcc=clang expose them (via `binary_function`/`unary_function`),
    ftlc has none (`src/rt/prelude/utility.hpp:187-263`). Each dir has `probe_member_typedefs.cpp`,
    `issue-draft.md`, `dedup-search.txt` (0 hits); min repro `min/probe_member_typedefs_min` is the
    `using T = std::plus<int>::first_argument_type;` snippet in issue-draft.md.
  - **Known, not re-filed**: 10/11/12/13 bit functors: typed `bit_and<int>{}(1.5,2.5)` etc. rejected by ftlc
    (`invalid operands 'double'`) vs gcc=clang accept — same root cause as known #1555 (typed bitwise
    functor primary `operator()` is a template on A,B and applies the operator to the unconverted arguments);
    17 less: `std::less l;` CTAD accepted in C++14 = known #1330; 20 logical_and: `logical_and<int>{}(0.5,0.5)` = 1
    on ftlc vs 0 gcc=clang = identical to known #1554.
- 拒绝 / ftlc-unsupported / not_run: 0

## FTM
`__cpp_lib_exchange_function` = 201304L, `__cpp_lib_integer_sequence` = 201304L,
`__cpp_lib_transparent_operators` = 201510L — identical on all three compilers → nothing for #701.

## Harness notes
- gcc runs with `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`; clang 23.1.7 uses libstdc++ 11 headers
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11`),
  `-L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`.
- In ftlc a `static_assert(std::is_same<std::less<int>::first_argument_type, int>::value)` does NOT diagnose
  (missing nested type dropped in static_assert condition — #410 family); the runtime trait probe or a
  `using T = ...::first_argument_type;` typedef use is the reliable repro.
- Non-DIFF observations: `noexcept(std::exchange(x,5))` gcc=1, clang=0, ftlc=1 (gcc!=clang);
  `std::integer_sequence<double>` accepted by all three at -std=c++14.
