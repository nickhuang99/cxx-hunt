# 06-constexpr-complex — DIFF

**Feature**: More constexpr for <complex> (FTM)* — P0415R1
**Why introduced**: P0415R1 (C++20) makes the "simple" complex operations (conj, norm, abs, arg, proj, polar, and all member/arithmetic operators) constexpr so complex arithmetic can be done in constant expressions.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/conj.html

## 穿透性用例
- `case.cpp`: constexpr use of P0415R1 members — std::conj and std::norm on std::complex<double>, evaluated at compile time and at run time (values agree 4.000000).
- `probe_transcendental.cpp` (DIFF minimal repro): constexpr std::sqrt(complex) — the transcendentals ([complex.transcendentals]) were only made constexpr in C++26 (__cpp_lib_constexpr_complex 202306L), NOT in C++20; the mirror cppreference sqrt page shows no constexpr for C++20; gcc 16.2.0 and clang 23.1.7 reject, ftlc accepts.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| probe_transcendental.cpp | 1/None | 1/None | 0/1 | false |

Stdout (case.cpp, all three): `v=4.000000 runtime=4.000000`

**Verdict: DIFF** — see result.txt for exact per-compiler stderr first line + md5s.
