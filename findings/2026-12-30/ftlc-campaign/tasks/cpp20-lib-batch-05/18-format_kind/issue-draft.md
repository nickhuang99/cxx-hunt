# issue-draft — C++20: std::format_kind (C++23 P2286R8) is visible in -std=c++20 (no std-version gate)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

`std::format_kind<R>` and the `std::range_format` enumeration are C++23 library entities
(P2286R8 "Formatting Ranges", [format.range.fmtkind], cppreference page marked "since C++23").
Under `-std=c++20` the name `std::format_kind` does not exist: gcc 16.2.0 and clang 23.1.7
both reject it. ftlc accepts it and evaluates `std::format_kind<std::vector<int>> == 3`
(sequence), i.e. its embedded <format> mirror exposes the C++23 range-format machinery
regardless of `-std=`.

## Reproduction (`repro_min.cpp`)

```cpp
#include <format>
#include <vector>
int main() { constexpr auto k = std::format_kind<std::vector<int>>; (void)k; return 0; }
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | **0** | 0 | (none) |
| gcc 16.2.0 | 1 | — | `error: 'format_kind' is not a member of 'std'` |
| clang 23.1.7 (libstdc++ 16.2 headers) | 1 | — | `error: no member named 'format_kind' in namespace 'std'` |

Control (`n18c23.cpp`, same source at `-std=c++23`): three-way cc=0, identical output `3 1 2`
(vector/map/set), i.e. the values are right when the entity is legitimately available; only the
C++20-mode visibility is wrong.

## Standard basis

- [format.range.fmtkind], P2286R8 (C++23), cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format_kind.html` ("(since C++23)"),
  ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/format.range.fmtkind.html`.

## Suspected source

`src/rt/prelude/format.hpp:254-266` — `enum class range_format`, `__ftl_fmt_kind`, and
`template <class R> constexpr range_format format_kind = __ftl_fmt_kind<R>();` are declared
unconditionally in the prelude with no `__builtin_ftl_cxx23()`-style guard (the prelude already
uses such version guards elsewhere, e.g. `__builtin_ftl_cxx26()` at format.hpp:1052).

## Dedup / relation to open issues

`dedup-search.txt`: no issue names format_kind; the FAMILY "newer-standard library entity with
no std-version gate" is already open as #1365 (is_clock in C++17), #1301 (constexpr unique_ptr
in C++20), #1233 (pair from tuple in C++17). New item; HP to decide standalone vs family merge.

<!-- ftlc-conformance-055-cpp20lib-b05:18 -->
