# issue-draft · 06-constexpr-complex — ftlc accepts constexpr std::sqrt(std::complex) under -std=c++20 (transcendentals are constexpr only in C++26)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed (false negative in diagnostics)

## Minimal repro (`probe_transcendental.cpp`)
```cpp
#include <complex>
constexpr double f() { std::complex<double> z(1.0, 2.0); return std::sqrt(z).real(); }
int main() { constexpr double v = f(); return (int)v; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 probe_transcendental.cpp -o out` (gcc: `-std=c++20 -O0`; clang: `-std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
| compiler | compile rc | run rc | first error / output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/06-constexpr-complex/probe_transcendental.c |
| clang 23.1.7 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/06-constexpr-complex/probe_transcendental.c |
| ftlc 0.5.5 | 0 | 1 | (no output) |

## Expected (标准依据)
ISO C++20 [complex.transcendentals]: in C++20 the complex transcendentals (sqrt, sin, pow, exp, log, proj ...) are NOT constexpr. P0415R1 (the 201711L value of __cpp_lib_constexpr_complex) constexpr-ified only the "simple" operations (conj, norm, abs, arg, polar, operators). The constexpr transcendentals are C++26 (__cpp_lib_constexpr_complex 202306L). The local cppreference mirror numeric/complex/sqrt.html shows no constexpr for C++20 (only the C++26 draft cxx-2026-12-02/complex.transcendentals.html does).

## Why this is a bug
ftlc 0.5.5 compiles and runs it (cc=0, run=1 — returning (int)sqrt(1+2i).real()). gcc 16.2.0 rejects under -std=c++20 (`constexpr double f() called in a constant expression`); clang 23.1.7 rejects under -std=c++20 (`constexpr function never produces a constant expression`). The same holds for std::sin, std::pow and std::proj under ftlc. The P0415R1 members conj/norm compile as constexpr in all three (case.cpp).

## Likely root cause
ftlc's embedded <complex> marks the whole transcendental set constexpr unconditionally; under -std=c++20 a constexpr call to sqrt/sin/pow is ill-formed.

## Dedup
See `dedup-search.txt` in this folder (local snapshot of all 1274 issues searched, plus GitHub search API on both routes repo:rysana-os/ftlc and author:nickhuang99).
