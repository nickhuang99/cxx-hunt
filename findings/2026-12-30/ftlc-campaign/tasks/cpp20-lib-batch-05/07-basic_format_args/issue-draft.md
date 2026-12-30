# issue-draft — C++20 [format.args]: std::basic_format_args is default-constructible in ftlc (accepts ill-formed)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

[format.args] (ISO C++20) declares `basic_format_args<Context>` with exactly ONE
constructor:

```
template <class... Args>
  constexpr basic_format_args(const format-arg-store<Context, Args...>& store) noexcept;
```

There is no default constructor. `std::format_args a{};` is therefore ill-formed
(gcc 16.2.0 and clang 23.1.7 both reject it). ftlc's
`template<class Ctx> struct basic_format_args` (`src/rt/prelude/format.hpp:795-797`) has
default member initializers for `__a`/`__n` and thus an implicit default constructor;
the program compiles and runs, `a.get(0)` returns a monostate arg (output `0`).

## Reproduction (`repro_min.cpp`)

```cpp
#include <format>
int main() { std::format_args a{}; (void)a.get(0); return 0; }
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | **0** | 0 | (no output; exit 0) |
| gcc 16.2.0 | 1 | — | `error: no matching function for call to 'std::basic_format_args<...>::basic_format_args()'` |
| clang 23.1.7 (libstdc++ 16.2 headers) | 1 | — | `error: no matching constructor for initialization of 'std::format_args'` |

## Standard basis

- [format.args] C++20, cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_args.html`
  (member functions: constructor from format-arg-store, `get`),
  ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/format.args.html`.

## Suspected source

`src/rt/prelude/format.hpp:795`: `template <class Ctx> struct basic_format_args { const __ftl_fmt_arg* __a = nullptr; long __n = 0; ... }`. Add `basic_format_args() = delete;` (or remove the member initializers and provide the converting ctor only).

## Dedup

`dedup-search.txt`: 2 GitHub queries total 0; full issue dump scan (#871..#1370) has no
match for basic_format_args default construction. New issue.

<!-- ftlc-conformance-055-cpp20lib-b05:07 -->
