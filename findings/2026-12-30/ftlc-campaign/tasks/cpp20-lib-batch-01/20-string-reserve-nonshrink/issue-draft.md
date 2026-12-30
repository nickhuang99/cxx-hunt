# issue-draft · 20-string-reserve-nonshrink — ftlc rejects the deprecated no-argument std::basic_string::reserve() overload under -std=c++20

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: rejects-valid (false positive diagnostic)

## Minimal repro (`min_noarg_reserve.cpp`)
```cpp
#include <string>
int main() { std::string s("abc"); s.reserve(); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_noarg_reserve.cpp -o out` (gcc: `-std=c++20 -O0`; clang: `-std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
| compiler | compile rc | run rc | first error / output |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | (no output) |
| clang 23.1.7 | 0 | 0 | (no output) |
| ftlc 0.5.5 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/20-string-reserve-nonshrink/min_noarg_reser |

## Expected (标准依据)
ISO C++20 [string.capacity] has BOTH overloads: `constexpr void reserve(size_type new_cap);` and `void reserve();` (the no-argument overload was deprecated in C++20 by P0966R1 and is removed only in C++26). cppreference string/basic_string/reserve.html: "(1) void reserve(size_type new_cap = 0) until C++20; (2) void reserve() (since C++20) (deprecated in C++20) (removed in C++26)". So `s.reserve()` is valid C++20 code.

## Why this is a bug
ftlc 0.5.5 rejects it: `error: too few arguments to function call` (cc=1) — under -std=c++20 (and c++23). gcc 16.2.0 accepts (cc=0) with only a -Wdeprecated-declarations warning; clang 23.1.7 accepts (cc=0) with `warning: reserve is deprecated`.

## Likely root cause
The prelude basic_string declares only the one-argument reserve(size_type) overload; the deprecated no-argument overload (still valid C++20/C++23) is missing.

## Dedup
See `dedup-search.txt` in this folder (local snapshot of all 1274 issues searched, plus GitHub search API on both routes repo:rysana-os/ftlc and author:nickhuang99).
