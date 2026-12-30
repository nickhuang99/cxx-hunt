# follow-up comment draft for EXISTING issue #1121 — `std::cmp_equal` also accepts `bool` (non-standard integer type) in C++20

**Status**: NOT a new issue. Same root cause as open **#1121** (“C++23: Integer comparison accepts floating-point types despite C++23 mandate”) — the `cmp_*` templates in ftlc's embedded library do not enforce that both arguments are standard or extended integer types ([utility.intcmp]/1).

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Second reproduction (`repro_min.cpp`)

```cpp
#include <utility>
int main() { return std::cmp_equal(true, 1); }  // bool is not a standard integer type
```

| Compiler | compile rc | note |
|---|---|---|
| ftlc 0.5.5 | **0** | accepted; run rc=1 (result of the comparison) |
| gcc 16.2.0 | 1 | `bits/intcmp.h:52:59: error: static assertion failed` (`__is_signed_or_unsigned_integer<bool>::value`) |
| clang 23.1.7 | 1 | `bits/intcmp.h:52:21: error: static assertion failed due to requirement 'std::integral_constant<bool, false>::value'` |

#1121 only shows `cmp_equal(1.0, 1.0)` (floating point, C++23). This C++20 case shows the same
missing type check also affects `bool` (and `char`/`wchar_t`), i.e. all non-integer arithmetic types.

## Standard basis

- [utility.intcmp]/1 (ISO C++20): “Mandates: Both `T` and `U` are standard integer types or extended integer types.” — `bool` is neither.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/intcmp.html`.

## Dedup

Search log `dedup-search.txt`: `cmp_equal` → #1121 (the existing one); `bool cmp_equal` → 0; `integer_comparison_functions` → 0;
`author:nickhuang99 cmp_` → 0. → comment on #1121, do not open a new issue.

<!-- ftlc-conformance-055-cpp20lib-b04:19 -->
