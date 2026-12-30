# cpp20-lib-batch-03 — FTLC C++20 library features three-way test (20 features)

Scope: `cpp20-lib-batch-03.features.txt` = `matrix/cpp20-lib-raw.tsv` lines 42-61 (P0602R4 … P1227R2),
all run with **`-std=c++20 -O0`** on ftlc 0.5.5 (x64-linux, source 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7.
clang 23.1.7 was driven with gcc16 libstdc++ headers (`-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0`
+x86_64-pc-linux-gnu +backward, `-L/mnt/sda1/gccdev/install/lib64 -lstdc++`), same recipe as batch-02.
ftlc runs always carry `FTLC_NOCACHE=1`; all intermediate files live in a `mktemp -d /tmp/ftlc-b03-XXXXXX` sandbox.

## Result: 20 rows × 9 columns (`batch-result.tsv`, no header)

`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`

| verdict | count | features |
|---|---|---|
| 支持 | 16 | P0602R4, P0608R3, P0771R1, P0896R4, P0919R3+P1690R1, P0972R0, P1006R1, P1020R1+P1973R1, P1085R2, P1165R1, P1209R0+P1115R3, P0339R6, P1001R2, P1024R3, P1164R1, P1227R2 |
| DIFF | 3 | P1007R3, P1032R1, P0811R3 |
| ftlc-unsupported | 1 | P1502R1 (header units: ftlc `error: FTLC does not support C++ modules other than 'import std;'`) |
| 拒绝 | 0 | — |
| not_run | 0 | — |

All 16 支持 rows have `gcc=clang=ftlc cc=0`, `run_rc=0` and byte-identical stdout (MD5 recorded per slug in `result.txt`).

## The three DIFF items (positive case three-way identical; negative probe diverges)

1. **p1007r3-assume-aligned** — `std::assume_aligned<3>(&x)` (N not a power of two): ISO [ptr.align]/5
   `Mandates: N is a power of two`. gcc/clang reject (`has_single_bit(3UL)` static_assert), ftlc cc=0.
   **New candidate** — `neg_align3.cpp`, `issue-draft.md`, `dedup-search.txt` (GitHub search: 0 hits).
2. **p1032r1-misc-constexpr** — `constexpr` `std::unique_ptr` (C++23 P2273R3) accepted by ftlc at `-std=c++20`:
   gcc/clang reject (non-literal type in constexpr function only in C++23), ftlc cc=0 + runs printing 42.
   **New candidate** — `neg_constexpr_unique_ptr.cpp`, `issue-draft.md`, `dedup-search.txt`
   (GitHub search: only #701 FTM; related family to our #1233).
3. **p0811r3-lerp-midpoint** — `static_assert(std::is_same_v<decltype(std::midpoint(1, 2.0)), double>)`
   (no mixed-type midpoint per [numeric.ops.midpoint]): gcc/clang cc=1, ftlc cc=0 (static_assert silently skipped).
   **DUPLICATE of open #410** (static_assert diagnosis dropped; same family as our #1223/#888/#925) —
   recorded as dup, **no new issue**; `issue-draft.md` + `dedup-search.txt` present.

## FTM macros (known #701 — recorded, not re-reported)

- `__cpp_lib_variant` ftlc=202102L vs gcc/clang=202106L
- `__cpp_lib_ranges` ftlc=201911L vs 202110L
- `__cpp_lib_smart_ptr_for_overwrite` ftlc undefined vs 202002L
- `__cpp_lib_array_constexpr`, `__cpp_lib_constexpr_dynamic_alloc` ftlc undefined vs 201811L / 201907L
- equal on all 3: `__cpp_lib_assume_aligned` 201811L, `__cpp_lib_erase_if` 202002L, `__cpp_lib_polymorphic_allocator` 201902L, `__cpp_lib_execution` 201902L, `__cpp_lib_interpolate` 201902L, `__cpp_lib_ssize` 201902L, `__cpp_lib_span` 202002L, `__cpp_lib_chrono` 201907L, `__cpp_lib_generic_unordered_lookup` 201811L.

## Layout

- `batch-result.tsv` — 20 rows, TAB-separated, 9 columns, no header.
- `<slug>/` — every slug has `case.cpp`, `cmd.txt`, `result.txt`, `verdict.md`;
  DIFF dirs also have `neg_*.cpp`, `issue-draft.md`, `dedup-search.txt`.
- `run3x.sh` — three-way harness (copied from batch-02 recipe, `-std=c++20`, clang with gcc16 headers).
