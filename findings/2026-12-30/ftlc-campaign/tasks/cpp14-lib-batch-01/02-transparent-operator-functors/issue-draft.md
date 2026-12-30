# Issue draft — class template argument deduction accepted under -std=c++14 (`std::less l;`)

- **Project**: rysana-os/ftlc
- **Version**: ftlc 0.5.5 (x64-linux); source HEAD `04df8fc49ed8`
- **Standard**: `-std=c++14 -O0`
- **Category**: DIFF (gcc 16.2.0 = clang 23.1.7 reject; ftlc accepts)
- **Feature**: 02-transparent-operator-functors — Transparent operator function objects (N3421)

## Summary

Under `-std=c++14` plain class template argument deduction (a C++17 feature, P0091R3) must be
rejected for `std::less` (which has no default template argument until C++17's
`template<class T = void>` default is prescribed — libstdc++ declares `template<typename _Tp = void>
struct less;` only `#if __cplusplus > 201103L`). ftlc accepts it in C++14 mode:

```cpp
// probe_ctad_less.cpp
#include <functional>
int main() { std::less l; return l(1, 2) ? 0 : 1; }
```

| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 `-std=c++14` | 1 (`missing template arguments before 'l'`) | not_run |
| clang 23.1.7 `-std=c++14` (libstdc++ 11) | 1 (`use of class template 'std::less' requires template arguments`) | not_run |
| ftlc 0.5.5 `-std=c++14` | **0** (deduces `less<void>`) | run rc=0 |

gcc=clang accept the same program at `-std=c++17`/`-std=c++20`.

The positive N3421 surface (`case.cpp`: all six void specializations present, `is_transparent`
typedef, mixed-type calls, constexpr call) is byte-identical on all three (md5 48b1f8d2).

Note: `docs/differences.md:35` states "Every `-std=c++` value below `c++26` compiles C++23" —
this finding is that statement in action for a library-level C++17 feature; HP may rule it
by-design (same class as #1233 which is open). File only if the campaign wants a single C++
library CTAD/`-std` leak issue.

## Dedup

See `dedup-search.txt`: `CTAD class template argument deduction` -> #1285 only (alias deduction
guide, C++20); `class template argument deduction less` -> #701; `CTAD std::less` -> 0. No duplicate.
