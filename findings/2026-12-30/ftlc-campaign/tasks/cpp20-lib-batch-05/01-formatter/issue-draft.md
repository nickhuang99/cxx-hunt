# issue-draft — C++20 [format.formatter.spec]: ftlc exposes disabled std::formatter<T> specializations as default/copy/move constructible

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

[format.formatter.spec]/1: "For all types T and CharT for which no specialization
std::formatter<T, CharT> is enabled, that specialization is a complete type and is disabled.
Disabled specializations do not meet the Formatter requirements, and the following are all false:
is_default_constructible_v, is_copy_constructible_v, is_move_constructible_v,
is_copy_assignable_v, is_move_assignable_v."

ftlc's primary template `template <class T, class C = char> struct formatter`
(`src/rt/prelude/format.hpp:418`) is an ordinary class with data members and no deleted
special members, so for a type with no formatter specialization all five traits are **true**
(gcc/clang: all false).

## Reproduction (`repro_min.cpp`)

```cpp
#include <format>
#include <type_traits>
#include <cstdio>
struct NoFmt { int v; };
int main() {
  printf("dc=%d cc=%d mc=%d ca=%d ma=%d\n",
    (int)std::is_default_constructible_v<std::formatter<NoFmt>>,
    (int)std::is_copy_constructible_v<std::formatter<NoFmt>>,
    (int)std::is_move_constructible_v<std::formatter<NoFmt>>,
    (int)std::is_copy_assignable_v<std::formatter<NoFmt>>,
    (int)std::is_move_assignable_v<std::formatter<NoFmt>>);
  return 0;
}
```

```sh
FTLC_NOCACHE=1 ftlc -std=c++20 -O0 repro_min.cpp -o f
LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 g++ -std=c++20 -O0 repro_min.cpp -o g
clang-23 -std=c++20 -O0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 \
  -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu \
  repro_min.cpp -o c -L/mnt/sda1/gccdev/install/lib64 -lstdc++
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | 0 | 0 | `dc=1 cc=1 mc=1 ca=1 ma=1` |
| gcc 16.2.0 | 0 | 0 | `dc=0 cc=0 mc=0 ca=0 ma=0` |
| clang 23.1.7 (libstdc++ 16.2 headers) | 0 | 0 | `dc=0 cc=0 mc=0 ca=0 ma=0` |

## Standard basis

- [format.formatter.spec]/1 (ISO C++20), cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/formatter.html`
  ("Disabled specializations ... the following are all false: is_default_constructible_v, ..."),
  ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/format.formatter.spec.html`.

## Suspected source

`src/rt/prelude/format.hpp:418` — `template <class T, class C> struct formatter { using
__ftl_primary_of = T; __ftl_fmt_spec __s; const C* __cb; ... }`: implicit default / copy /
move ctor and assignment are generated. Making the primary template's special members
`= delete` (or guarding them with `requires` on an "enabled" trait) would fix the traits.
Note that ftlc uses the class for its built-in formatters via partial-specialization-style
`__ftl_fmt_spec` state, so the change must only affect the primary template.

## Dedup

`dedup-search.txt`: 3 GitHub search queries total 0; full issue dump scan (#871..#1370, 500)
has no match for "disabled formatter trait". Related family (different symptom): #1263
(format() non-const accepted), #1363 (range_formatter accepts non-formattable T).

<!-- ftlc-conformance-055-cpp20lib-b05:01 -->
