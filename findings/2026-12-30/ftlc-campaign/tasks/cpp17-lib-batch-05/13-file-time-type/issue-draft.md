# [draft for HP review] -std=c++17 ftlc accepts C++20 std::chrono::is_clock (newer-standard library leak)

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
Standard: -std=c++17 -O0 (also reproduces with -std=c++20: gcc/clang accept there)

## Reproducer (probe_is_clock.cpp)

```cpp
#include <chrono>
static_assert(std::chrono::is_clock<std::chrono::system_clock>::value, "system_clock is a clock");
int main(){ return 0; }
```

## Actual

ftlc 0.5.5: `-std=c++17` cc=0, runs and returns 0. Same under -std=c++20 / -std=c++23.

## Expected

gcc 16.2.0 -std=c++17: cc=1 — `'is_clock' is not a member of 'std::chrono'`
clang 23.1.7 -std=c++17: cc=1 — `no member named 'is_clock' in namespace 'std::chrono'`
Both accept under -std=c++20 (P1467? no — [time.traits.is.clock], C++20 library).

## Standard

`std::chrono::is_clock` / `is_clock_v` are defined only since C++20 ([time.traits.is.clock], cppreference chrono/is_clock.html). Under -std=c++17 the program is ill-formed; ftlc accepts it (accepts-ill-formed / leak of a C++20 library symbol into C++17 mode).

## Root cause (source)

src/rt/prelude/chrono.hpp:295 `template <class T> struct is_clock : bool_constant<requires {...}> {};` and `is_clock_v` are defined unconditionally (no standard-mode guard); ftlc compiles every -std below c++26 as C++23 (docs/differences.md:33-35) so the symbol is visible in -std=c++17.

## Dedup

See dedup-search.txt — `is_clock`, `chrono is_clock`, `std::chrono is_clock` all total_count=0. Same family as #1330 / #1329 / #1233 (newer-standard library leaks) but a different symbol; not a duplicate.

## Note

docs/differences.md states "Every -std=c++ value below c++26 compiles C++23" — HP may rule this by-design like the floating NTTP case (cpp17-lang-batch-03/auto-nttp).
