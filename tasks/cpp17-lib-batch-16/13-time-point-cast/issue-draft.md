# issue-draft — time_point_cast omits the ToDuration-is-a-duration constraint

## status
NEW candidate, no duplicate (dedup-search.txt). Family: #1044 (duration_cast/floor/ceil/round), #1142 (time_point floor/ceil/round).

## Version
ftlc 0.5.5 (x64-linux), sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7; source snapshot HEAD 04df8fc49ed8; flags `-std=c++17 -O0`

## Repro (repro_min.cpp)
```cpp
#include <chrono>
#include <cstdio>
#include <type_traits>
using namespace std::chrono;
using TP = time_point<system_clock, seconds>;
template <class T, class = void> struct valid : std::false_type {};
template <class T> struct valid<T, std::void_t<decltype(time_point_cast<int>(std::declval<T>()))>> : std::true_type {};
int main() { printf("tcast_int_valid=%d\n", (int)valid<TP>::value); }
```
| compiler | cc | output |
|---|---|---|
| gcc 16.2.0 (`-std=c++17`) | 0 | `tcast_int_valid=0` |
| clang 23.1.7 (gcc16 headers) | 0 | `tcast_int_valid=0` |
| **ftlc 0.5.5** | 0 | `tcast_int_valid=1` |

## Standard basis
- C++17 [time.point.cast]/1: "This function shall not participate in overload resolution unless ToDuration is a specialization of duration."
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time_point/time_point_cast.html`
- ftlc source: `src/rt/prelude/chrono.hpp:411` — `template <class D, class C, class D1> time_point<C, D> time_point_cast(const time_point<C, D1>& t)` has no constraint on D.
