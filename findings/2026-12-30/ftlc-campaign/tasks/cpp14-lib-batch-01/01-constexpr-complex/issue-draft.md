# Issue draft — ftlc accepts constexpr non-member std::complex operators under -std=c++14 (C++20 P0415R1 constexpr complex leaks into C++14/17)

- **Project**: rysana-os/ftlc
- **Version**: ftlc 0.5.5 (x64-linux); source HEAD `04df8fc49ed8`
- **Standard**: `-std=c++14 -O0` (same at `-std=c++17`)
- **Category**: DIFF (gcc 16.2.0 = clang 23.1.7 reject; ftlc accepts)
- **Feature**: 01-constexpr-complex — constexpr for <complex> (N3302)

## Summary

N3302 (C++14) makes the complex constructor, `real()`/`imag()` and assignment constexpr. The
non-member arithmetic operators (`operator+`, `-`, `*`, `/`, unary `-`, `==`) became constexpr only
in **C++20 (P0415R1)**. Under `-std=c++14`, ftlc accepts them in constant expressions:

```cpp
#include <complex>
constexpr std::complex<double> a(1.0, 2.0), b(3.0, 4.0);
constexpr std::complex<double> s = a + b;   // C++20 only
constexpr std::complex<double> c = -a;      // C++20 only
constexpr bool e = (a == b);                // C++20 only
int main() { return (int)s.real(); }
```

(`probe_constexpr_complex_operator_plus.cpp` uses the first form; `-a`, `a*b`, `a == b` were also
checked to be accepted by ftlc and rejected by gcc=clang.)

| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 `-std=c++14` | 1 (`call to non-'constexpr' function std::operator+(const complex&, const complex&)`) | not_run |
| clang 23.1.7 `-std=c++14` (libstdc++ 11) | 1 (`constexpr variable 's' must be initialized by a constant expression`) | not_run |
| ftlc 0.5.5 `-std=c++14` | **0** | run rc=0, prints `4.0` |

At `-std=c++20`: gcc accepts (libstdc++ 13+), clang with libstdc++ 11 rejects; ftlc accepts in all
modes. The embedded ftlc `<complex>` (`src/rt/prelude/cmath.hpp:785-860`) marks all member operators
and the non-member operators unconditionally `constexpr`, with no `__cpp_lib_constexpr_complex`
mode gate (ftlc defines `__cpp_lib_constexpr_complex=201711L` even under `-std=c++14`).

## Expected

Under `-std=c++14`/`-std=c++17` the non-member `operator+` etc. are not constexpr, so the program is
ill-formed. (cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex.html`: feature
macro `__cpp_lib_constexpr_complex 201711L (C++20) constexpr simple complex mathematical functions`;
ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/complex.syn.html` shows the synopsis with constexpr,
which is the C++26 draft — the C++20 P0415R1 paper introduced it.)

## Dedup

See `dedup-search.txt`: `complex constexpr` -> only #1294 (C++20 transcendentals, different),
#91 (namespace); `constexpr operator+ complex` -> #91; `operator+ complex C++14` -> 0.
Related shape: #1233 (pair ctor leak). No duplicate → candidate for HP review.
