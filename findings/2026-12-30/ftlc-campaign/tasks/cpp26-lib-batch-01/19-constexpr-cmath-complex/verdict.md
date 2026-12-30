# 19-constexpr-cmath-complex — 支持

**Feature**: More constexpr for <cmath> and <complex> (FTM)* (FTM)* — P1383R2
**Why introduced**: P1383R2 makes more <cmath> functions (sqrt, pow, sin, abs, ...) and <complex> non-member operations constexpr so they can be used in constant expressions.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex.html ; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/complex.syn.html (constexpr abs(complex))

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 0/0 | false |
| min_constexpr_complex_abs.cpp | 1/None | 1/None | 0/0 | false |

**FTM**: __cpp_lib_constexpr_cmath: ftlc/gcc/clang all undefined (macro is not in libstdc++ yet); __cpp_lib_constexpr_complex: ftlc=201711L gcc=201711L clang=201711L

**Verdict: 支持** — case.cpp: gcc and ftlc byte-identical (a=4 b=1024 c=3.5 d=0, md5 4d3c7cc607c7867c212432a6b8e6ef6c — constexpr sqrt/pow/abs/sin), clang 23.1.7 cc=1 (clang cannot constant-fold std::sqrt at all; control clang+gcc16 headers also cc=1). min_constexpr_complex_abs.cpp: `constexpr double a = std::abs(std::complex<double>(3,4))` — ftlc cc=0 run "5" (implements the C++26 [complex.value.ops] constexpr abs), gcc 16.2.0 and clang reject (libstdc++16 complex has no constexpr std::abs yet). ftlc is ahead of gcc here; NOT a ftlc deficiency (same class as p2870r3 in batch-02: ftlc correct, gcc/clang lag) -> 支持.

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
