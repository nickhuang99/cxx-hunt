# issue-draft — P2418R2/LWG3636: ftlc accepts a formatter whose format() member is not const

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++23 -O0` (FTLC_NOCACHE=1)
**Related**: P2418R2 (DR20) — `formattable_with` checks `const Formatter cf; cf.format(t, fc)` (LWG 3636).

## Summary
`std::format("{}", x)` must reject a `std::formatter<T, char>` whose `format` member is not `const` (the concepts/formatter requirements call `format` on a `const Formatter`). gcc 16.2.0 and clang 23.1.7 reject; ftlc 0.5.5 accepts and prints `[7]`.

## Minimal repro (`neg_nonconst_format.cpp`)
```cpp
#include <format>
#include <cstdio>
#include <string>
struct NV { int v; };
template<> struct std::formatter<NV, char> {
  constexpr auto parse(std::format_parse_context& ctx){ return ctx.begin(); }
  auto format(NV& x, std::format_context& ctx) { return std::format_to(ctx.out(), "{}", x.v); } // non-const
};
int main(){ NV x{7}; std::string s = std::format("{}", x); printf("[%s]\n", s.c_str()); }
```

## Actual vs expected
| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 (`no matching function for call to basic_format_arg... basic_format_arg(NV&)`) | not_run |
| clang 23.1.7 (c++/16.2.0 hdr) | 1 (`no matching constructor for ... basic_format_arg`) | not_run |
| **ftlc 0.5.5** | **0** | **`[7]`** |

(The positive shape — `format(Gen&, ctx) const` on a non-const-usable type — is accepted by all three and is in `case.cpp`.)

## Standard reference
- cppreference (local mirror) `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/formattable.html`: `/* formattable_with */ = semiregular<Formatter> && requires(Formatter& f, const Formatter& cf, T&& t, Context fc, ... pc) { f.parse(pc) -> ...; cf.format(t, fc) -> ...; }` — `cf` is `const Formatter`.
- `format.html` DR table: P2418R2 "objects that are neither const-formattable nor copyable (such as generator-like objects) are not formattable — allow formatting these objects".

## Dedup
`dedup-search.txt` (anonymous search API, 2026-12-30):
- `repo:rysana-os/ftlc formatter non-const` — 1 (#701 feature-test macros; unrelated)
- `repo:rysana-os/ftlc formatter const format` — 5 (#770, #730, #701, #258, #404; none about missing const on format())
- `repo:rysana-os/ftlc formattable` — 2 (#334 formatter default-constructible, #701)
- `repo:rysana-os/ftlc formatter 2418` — 0
Not found → new issue candidate (HP to verify before filing).
