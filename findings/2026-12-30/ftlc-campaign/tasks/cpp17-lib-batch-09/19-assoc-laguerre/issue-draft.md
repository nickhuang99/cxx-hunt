# [draft for HP review] C++17 math special functions: 15 long double overloads (`*l`) are missing (rejects valid C++17)

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
Flags: `-std=c++17 -O0`

## Summary
C++17 `<cmath>` provides three overloads for every mathematical special function (double / float / long double),
named `assoc_laguerrel` etc. ([sf.cmath] / P0226R1). ftlc defines the double and float forms but **none of the
long double forms**: `std::assoc_laguerrel(1,1,0.5L)` is `use of undeclared identifier`. gcc 16.2.0 and
clang 23.1.7 accept.

## Minimal repro (probe_long_double.cpp)
```cpp
#include <cmath>
#include <cstdio>
int main(){ printf("%.4Lf\n", std::assoc_laguerrel(1, 1, 0.5L)); return 0; }
```

## Actual vs expected (-std=c++17 -O0)
| compiler | compile rc | result |
|---|---|---|
| gcc 16.2.0 | 0 | run=0, `1.5000` |
| clang 23.1.7 | 0 | run=0, `1.5000` |
| **ftlc 0.5.5** | **1** | `error: use of undeclared identifier 'assoc_laguerrel'` |

## Scope (measured 2026-12-30: 69 special-function names x 3 forms, -std=c++17 -O0)
Missing `...l` (long double) overloads in ftlc (15): assoc_laguerrel, assoc_legendrel, betal, comp_ellint_1l,
comp_ellint_2l, comp_ellint_3l, ellint_1l, ellint_2l, ellint_3l, expintl, hermitel, legendrel, laguerrel,
riemann_zetal, sph_legendrel — gcc=clang accept all 15. All double/float forms (bessel, beta, ellint, expint,
hermite, legendre, laguerre, zeta, sph_bessel...) agree 3-way.

## Standard / docs
- cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/assoc_laguerre.html`
  (title "std::assoc_laguerre, std::assoc_laguerref, std::assoc_laguerrel"), and the [sf.cmath] synopsis.
- ftlc source: `src/rt/prelude/cmath.hpp:152` (double `assoc_laguerre`), `:335` (`assoc_laguerref`); no `*l` forms.
- ftlc docs/differences.md does not declare the long double overloads missing (only precision/errno notes).

## Dedup
See `dedup-search.txt`: assoc_laguerrel 0; assoc_legendrel 0; "long double" "special functions" 0;
meta 0; only #701 (FTM) hit. New candidate.

## Note
Also seen: `std::assoc_laguerre(1,1,0.5L)` returns `double` (not long double) in ftlc vs long double in gcc/clang —
same missing-overload root cause (there is no long double overload to select).
