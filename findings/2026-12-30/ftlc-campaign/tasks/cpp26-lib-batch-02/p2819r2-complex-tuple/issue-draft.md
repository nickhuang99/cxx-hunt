# issue-draft · p2819r2-complex-tuple — std::complex tuple protocol incomplete: tuple/pair conversion missing

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: rejects-valid (P2819R2 + P2165R4)

## Minimal repro (`min/min.cpp`)
```cpp
#include <complex>
#include <tuple>
int main(){ std::tuple<double,double> t = std::complex<double>(1.5, 2.5); return std::get<0>(t)==1.5 ? 0 : 1; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min/min.cpp -o out`

## Observed
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | — |
| clang 23.1.7 | 0 | 0 | — |
| ftlc 0.5.5 | 1 | — | `error: cannot convert ... from 'std::complex<double>' to 'std::tuple<double, double>' in the initialization of 't'` |

Pieces ftlc DOES have: `tuple_size<complex<T>> == 2`, `tuple_element`, `get<I>(c)` (returns reference), structured
binding `auto [r,i] = c` — all work (`case.cpp`: `1.5 -2.5` / `4.0 5.0 2`).
Missing: `std::tuple` converting constructor from a tuple-like `std::complex` (P2165R4, enabled when P2819R2 gives
`__is_tuple_like_v<complex<T>> == true`), and `std::pair` conversion from complex (same root: `std::pair<double,double> p = c`).

## Expected (standard basis)
ISO C++26 [complex.tuple] (P2819R2) + [tuple.cnstr] P2165R4: tuple and pair constructors accept any tuple-like type.
cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex.html`; draft `cxx-2026-12-02/complex.tuple.html`

## Dedup
GitHub search `repo:rysana-os/ftlc complex+tuple_size` → 0; `P2819` → 0. No known issue.
