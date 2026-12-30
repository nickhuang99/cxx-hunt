# issue-draft — C++20 [format.fmt.string]: std::format_string<int> accepts an invalid format-spec (`"{:s}"`) — same root cause as OPEN #995 item 2

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

[format.fmt.string]/1-3: `basic_format_string`'s converting constructor is `consteval`, and a
call is not a core constant expression unless the wrapped string is a valid format string for
`Args...`. `std::format_string<int> fs("{:s}");` must therefore be ill-formed at compile time
(`{:s}` is a string specifier, not valid for `int`).

gcc 16.2.0 / clang 23.1.7 both reject it. ftlc accepts it (compile rc 0, run rc 0, no output),
because ftlc's constructor is an ordinary `constexpr` and performs no validation
(`src/rt/prelude/format.hpp:899-905`). Note: when the string is passed to `std::format` itself
ftlc does diagnose the bad spec at compile time via its `format` hook — only the direct
`basic_format_string` construction / `format_string<...>` variable escapes the check.

## Reproduction (`repro_min.cpp`)

```cpp
#include <format>
int main() { std::format_string<int> fs("{:s}"); (void)fs; return 0; }
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | **0** | 0 | (none) |
| gcc 16.2.0 | 1 | — | `error: call to consteval function 'std::basic_format_string<char, int>::basic_format_string<char [5]>("{:s}")' is not a constant expression` |
| clang 23.1.7 (libstdc++ 16.2 headers) | 1 | — | `error: call to consteval function ... is not a constant expression` |

## Standard basis

- [format.fmt.string] C++20, cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_string.html`
  ("constexpr basic_format_string ... raising compile error if the argument is not a format string"),
  ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/format.fmt.string.html`.

## Suspected source

`src/rt/prelude/format.hpp:899-905` — `template <class S> requires is_convertible_v<const S&, __sv> constexpr basic_format_string(const S& s)` should be `consteval` and validate the format string against `A...` (or reuse the `__ftl_fmt_check` hook already used at the `std::format` call site).

## Dedup / relation to open issues

`dedup-search.txt`: **OPEN #995** ("C++23 library: std::format accepts runtime format strings
and invalid nested argument IDs", item 2: the constructor is `constexpr` rather than `consteval`
and does not check). Same root cause — this probe is the direct-construction instance.
**Do not open a new issue**; suggest adding this repro as a comment on #995 (HP decision).

<!-- ftlc-conformance-055-cpp20lib-b05:08 -->
