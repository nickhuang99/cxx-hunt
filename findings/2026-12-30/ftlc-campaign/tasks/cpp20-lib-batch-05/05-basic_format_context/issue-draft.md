# issue-draft — C++20 [format.context]: ftlc's basic_format_context has no locale() member (rejects-valid)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

[format.context] (ISO C++20) synopsis of `basic_format_context<Out, charT>`:

```
constexpr basic_format_arg<basic_format_context> arg(size_t id) const noexcept;
std::locale locale();
constexpr iterator out();
constexpr void advance_to(iterator it);
```

`locale()` is a required public member (a formatter's format() may call `fc.locale()`).
ftlc's `basic_format_context<__ftl_fmt_iter, char>` specialization
(`src/rt/prelude/format.hpp:162-171`) declares only `out()`, `advance_to()`, `arg()` — there is
no `locale()`. Any user formatter that calls `ctx.locale()` is rejected by ftlc while gcc/clang
accept it. (Also: the same specialization has no deleted copy constructor, so
`std::is_copy_constructible_v<std::format_context>` is true in ftlc vs false in gcc/clang —
[format.context] deletes copy ctor/assignment.)

## Reproduction (`repro_min.cpp`)

```cpp
#include <format>
#include <cstdio>
struct L { };
template <> struct std::formatter<L> {
  constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }
  auto format(const L&, std::format_context& ctx) const {
    std::locale loc = ctx.locale();
    return std::format_to(ctx.out(), "x");
  }
};
int main() { printf("%s\n", std::format("{}", L{}).c_str()); return 0; }
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | **1** | — | `error: no member function named 'locale' in 'std::basic_format_context<__ftl_fmt_iter, char>'` |
| gcc 16.2.0 | 0 | 0 | `x` |
| clang 23.1.7 (libstdc++ 16.2 headers) | 0 | 0 | `x` |

Second measured fact (case probe `n05locale.cpp`): `std::is_copy_constructible_v<std::format_context>`
— ftlc 1, gcc 0, clang 0.

## Standard basis

- [format.context] C++20, cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_context.html`
  (member functions: `arg`, `locale`, `out`, `advance_to`; copy ctor/assign deleted),
  ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/format.formatter.html`
  (section [format.context]).

## Suspected source

`src/rt/prelude/format.hpp:152-171` (`basic_format_context` generic + `<__ftl_fmt_iter,char>`
specialization): add `std::locale locale() { return std::locale(); }` and delete the copy
ctor/assignment.

## Dedup

`dedup-search.txt`: GitHub search total 0; full dump scan (#871..#1370) has no match. New issue.

<!-- ftlc-conformance-055-cpp20lib-b05:05 -->
