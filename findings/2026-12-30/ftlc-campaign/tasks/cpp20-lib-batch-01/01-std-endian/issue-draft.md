# issue-draft · 01-std-endian — ftlc accepts implicit conversion from scoped enum std::endian to int

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed (false negative in diagnostics)

## Minimal repro (`min_endian_to_int.cpp`)
```cpp
#include <bit>
int main() { int x = std::endian::little; (void)x; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_endian_to_int.cpp -o out` (gcc: `-std=c++20 -O0`; clang: `-std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
| compiler | compile rc | run rc | first error / output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/01-std-endian/min_endian_to_int.cpp:2:35: e |
| clang 23.1.7 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/01-std-endian/min_endian_to_int.cpp:2:18: e |
| ftlc 0.5.5 | 0 | 0 | (no output) |

## Expected (标准依据)
ISO C++20 [dcl.enum] (scoped enumeration): "An enumeration of scoped type (enum class) has no implicit conversion to int" — only explicit static_cast works. std::endian is specified in [support.types.endian] / P0463R1 as `enum class endian { little = ..., big = ..., native = ... }`; the local cppreference mirror types/endian.html declares it `enum class endian`.

## Why this is a bug
ftlc 0.5.5 compiles and runs it (cc=0, run=0). gcc 16.2.0 rejects (`cannot convert std::endian to int`); clang 23.1.7 rejects (`cannot initialize a variable of type int with an rvalue of type std::endian`). Note ftlc itself reports std::is_convertible_v<std::endian,int> == 0, and `std::endian e = ...; int x = e;` also compiles; a plain user `enum class E{a}; int x = E::a;` IS rejected by ftlc — the hole is in the handling of the prelude enum std::endian.

## Likely root cause
The semantic check rejecting implicit scoped-enum -> int conversion is bypassed when the source has the prelude type std::endian (the implicit conversion is accepted while the __is_convertible trait answers correctly).

## Dedup
See `dedup-search.txt` in this folder (local snapshot of all 1274 issues searched, plus GitHub search API on both routes repo:rysana-os/ftlc and author:nickhuang99).
