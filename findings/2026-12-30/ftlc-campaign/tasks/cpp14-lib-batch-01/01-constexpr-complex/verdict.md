# 01-constexpr-complex — DIFF

**Feature**: constexpr for <complex> — N3302
**Why introduced**: N3302 makes std::complex a literal type usable in constant expressions (constructor, real()/imag(), assignment); the non-member arithmetic operators become constexpr only later (C++20 P0415R1).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex.html, .../numeric/complex/real.html, .../numeric/complex/imag.html; ISO draft /mnt/sda3/diabloforum/cxx-2026-12-02/complex.syn.html, complex.members.html, complex.member.ops.html, complex.ops.html

## 穿透性用例 (case.cpp)
- `constexpr std::complex<double>` / `<float>`: constructor + `real()`/`imag()` in `static_assert`; copy ctor, defaulted `operator=` used inside a constexpr function; constexpr array of complex; runtime print `%.1f %.2f` of the same values.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `21e56eccb24dfd3fcfa6f5d0436857fe` |
| probe_constexpr_complex_operator_plus.cpp | 1/NA | 1/NA | 0/0 | DIFF |

Stdout (all three, case.cpp): `1.0 2.0 0.50 2.0 1.5`

**Verdict: DIFF** — case.cpp positive surface (N3302: literal complex, real/imag/assign in constant expressions) agrees on all three (cc=0, run=0, md5 21e56ecc). DIFF probe: ftlc accepts the C++23-mode constexpr non-member operators (`constexpr std::complex<double> s = a + b;`, also `-a`, `a*b`) under -std=c++14 where gcc=clang reject (operator+ is not constexpr before C++20). Same shape as the std-mode leak #1233; no duplicate issue found — draft in issue-draft.md (note: docs/differences.md declares -std=c++<26 compiles C++23, so HP may rule it by-design).

FTM: `__cpp_lib_constexpr_complex` = 201711L (ftlc) — gcc 16.2 / clang 23.1.7 do NOT define it in -std=c++14 (value 201711L is the C++20 value) → #701-class FTM value/definition difference, not re-reported.

## 探针 (DIFF)
ftlc cc=0 run=0 (out 4.0), gcc cc=1 `call to non-'constexpr' function std::operator+(const complex&, const complex&)`, clang cc=1 `constexpr variable 's' must be initialized by a constant expression`. Same in -std=c++17; with -std=c++20 gcc accepts (clang still rejects, libstdc++ 11 header).

See `issue-draft.md` and `dedup-search.txt` for the duplicate check.
