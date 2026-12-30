# issue-draft — C++20: std::formattable (C++23 P2286R8) concept is visible in -std=c++20 (no std-version gate)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

`std::formattable<T, CharT>` is a C++23 concept (P2286R8 "Formatting Ranges",
[format.formattable], cppreference page marked "since C++23"). Under `-std=c++20` the name
does not exist: gcc 16.2.0 and clang 23.1.7 both reject it. ftlc accepts
`std::formattable<int, char>` and evaluates it to `true` in C++20 mode, i.e. the concept is
declared without a std-version guard in its embedded <format> mirror.

## Reproduction (`repro_min.cpp`)

```cpp
#include <format>
int main() { static_assert(std::formattable<int, char>); return 0; }
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | **0** | 0 | (none) |
| gcc 16.2.0 | 1 | — | `error: 'formattable' is not a member of 'std'` |
| clang 23.1.7 (libstdc++ 16.2 headers) | 1 | — | `error: no member named 'formattable' in namespace 'std'` |

Control (`n20c23.cpp`, same probe at `-std=c++23`): three-way cc=0, identical output
`1 1 0 1` (int / vector<int> / non-formattable struct / const int&). The predicate itself agrees
with gcc/clang; only the C++20-mode visibility is wrong.

## Standard basis

- [format.formattable], P2286R8 (C++23), cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/formattable.html` ("(since C++23)"),
  ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/format.formattable.html`.

## Suspected source

`src/rt/prelude/format.hpp:630` — `template <class T, class C> concept formattable = ...;`
declared unconditionally, together with the `__ftl_fmt_own`/`__ftl_fmt_builtin` helpers it
depends on (:622-648).

## Dedup / relation to open issues

`dedup-search.txt`: no issue names `std::formattable` being visible in C++20; the FAMILY
"newer-standard library entity with no std-version gate" is open as #1365 / #1301 / #1233.
Related: #1363 (range_formatter accepts non-formattable T), #1263 (format() non-const accepted).
New item; HP to decide standalone vs family merge.

<!-- ftlc-conformance-055-cpp20lib-b05:20 -->
