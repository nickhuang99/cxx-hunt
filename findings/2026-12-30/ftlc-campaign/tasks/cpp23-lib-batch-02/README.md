# cpp23-lib-batch-02 — FTLC C++23 library features three-way test (21 features)

Scope: `cpp23-lib-batch-02.features.txt` (P1147R1 … P0429R9), all run with `-std=c++23 -O0` on
ftlc 0.5.5 (x64-linux, source 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7.
clang 23.1.7 was driven with `-nostdinc++` + gcc16 libstdc++ headers (`/mnt/sda1/gccdev/install/include/c++/16.2.0`)
because the machine's default `/usr/include/c++/11` headers fail to parse under `-std=c++23`.

## Result: 21 rows × 9 columns (`batch-result.tsv`)

| verdict | count | features |
|---|---|---|
| 支持 | 18 | P1147R1, P1072R10, P0798R8, P0288R9, P2401R0, P2251R1, P0323R12, P0533R9, P0627R6, P1413R3, P2255R2, P2273R3, P1206R7, P2440R1, P2441R2, P2442R1, P2443R1, P0009R18 |
| DIFF | 3 | P2340R1, P2387R3, P0429R9 |
| ftlc-unsupported | 0 | — |
| 拒绝 | 0 | — |

No `not_run` rows: all 21 features were compiled and run on all three compilers.

## Reading notes

- **P0533R9 (constexpr cmath)**: gcc16 = ftlc = pass with identical output; clang 23.1.7 rejects because it cannot
  constant-fold `__builtin_sqrt` at all (probe `clang_constexpr_probe.cpp`). Since gcc == ftlc, this is not a DIFF.
- **FTM macros**: several `__cpp_lib_*` macros are missing or lower-valued in ftlc (`__cpp_lib_optional`,
  `__cpp_lib_expected`, `__cpp_lib_constexpr_memory`, `__cpp_lib_containers_ranges`, `__cpp_lib_flat_map/set`,
  `__cpp_lib_mdspan`). Known #701 — recorded per feature, NOT re-reported.
- **DIFF items** each carry a minimal repro, `issue-draft.md` and `dedup-search.txt`:
  1. **P2340R1**: ftlc accepts `std::UINT64_MAX` / `std::INT32_MAX` (macro name qualified with `std::`) → ill-formed, gcc/clang reject.
  2. **P2387R3**: `noexcept(std::plus<int>{}(1,2))` is `1` in ftlc vs `0` in gcc/clang (also `less`, `equal_to`, `minus`;
     the prelude functors at `src/rt/prelude/utility.hpp:210` have no noexcept, yet ftlc's `noexcept()` reports true;
     a user template functor of identical shape is reported correctly as `0`).
  3. **P0429R9**: ftlc accepts binding a non-const lvalue reference to a class-type prvalue
     (`auto& r = *flat_map.begin();`), generalized to `struct P; P make(); auto& r = make();` — gcc/clang reject per [dcl.init.ref].

## Layout

- `batch-result.tsv` — 21 rows, TAB-separated, no header:
  `feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`
- `<feature-slug>/` — `case.cpp`, `cmd.txt`, `result.txt` (three-way compile/run/stdout MD5 + error lines),
  `verdict.md`; DIFF dirs also have `repro_*.cpp` / `neg_*.cpp`, `issue-draft.md`, `dedup-search.txt`.

Sandbox for all intermediate files: a `mktemp -d /tmp/ftlc-b02-XXXXXX` directory (not committed).
