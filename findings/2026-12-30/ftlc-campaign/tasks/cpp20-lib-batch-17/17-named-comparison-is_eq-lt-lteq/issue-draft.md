# C++20: `std::is_eq(1)` / `is_lt` / `is_lteq` accept non-ordering arguments because `int` converts to `partial_ordering`

**Status**: SAME root cause as the `05-strong_ordering/issue-draft.md` draft. Fold into the single new issue.

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp`)

```cpp
#include <compare>
#include <cstdio>
int main() { std::printf("%d\n", (int)std::is_eq(1)); return 0; }
```

| compiler | compile rc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `error: could not convert '1' from 'int' to 'std::partial_ordering'` |
| clang 23.1.7 | 1 | `error: no matching function for call to 'is_eq'` (`int` not convertible to `partial_ordering`) |
| **ftlc 0.5.5** | **0** | accepted; prints `0` |

## Standard basis

- ISO C++20 [cmp.categories] / [utility]: `is_eq(partial_ordering c)` — the only parameter accepted is `partial_ordering` (the ordering types are non-convertible from `int`).
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/named_comparison_functions.html` (example section incomplete, signature `constexpr bool is_eq(partial_ordering cmp) noexcept`).

## Observed ftlc source

- `/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/utility.hpp:116-121`: `constexpr bool is_eq(partial_ordering c) noexcept { return c == 0; }` etc. The permissive `int -> partial_ordering` conversion makes `std::is_eq(1)` compile.
