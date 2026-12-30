# [draft for HP review] ftlc accepts C++20 std::ranges::sort / <ranges> under -std=c++17

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
Flags: `-std=c++17 -O0`

## Summary
`std::ranges` (namespace, `<ranges>`, `std::ranges::sort`) is C++20 (P0896R4). Under `-std=c++17`
gcc 16.2.0 and clang 23.1.7 reject; ftlc 0.5.5 compiles and runs it (cc=0). Same family as #1365
(`std::chrono::is_clock`), #1330, #1329, #1233 — newer-standard library leak.

## Minimal repro (case.cpp)
```cpp
#include <algorithm>
#include <vector>
#include <ranges>
#include <cstdio>
int main(){
  std::vector<int> v{3,1,2};
  std::ranges::sort(v);
  std::printf("%d,%d,%d\n", v[0], v[1], v[2]);
  return 0;
}
```

## Actual vs expected (-std=c++17 -O0)
| compiler | compile rc | result |
|---|---|---|
| gcc 16.2.0 | 1 | `error: 'std::ranges' has not been declared` |
| clang 23.1.7 | 1 | `error: no member named 'ranges' in namespace 'std'` |
| **ftlc 0.5.5** | **0** | run rc=0, prints `1,2,3` |

ftlc predefined macros under `-std=c++17`: `__cplusplus=202302`, `__cpp_lib_ranges=201911L` (same for
`-std=c++11/14/17/20/23`). ftlc `docs/differences.md:33-35`: "Every `-std=c++` value below `c++26`
compiles C++23" — HP may rule this by-design like #1365 family.

## Standard
- C++20 [ranges], P0896R4; cppreference local `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/sort.html`
  (page labelled `(since C++20)`), `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges.html`.

## Dedup
See `dedup-search.txt` — `ranges::sort` 5 hits unrelated; `ranges header accepted c++17` 0;
`std::ranges c++17 accept` 0; `"ranges" "c++17"` 5 unrelated. Family #1365/#1330/#1329/#1233, different symbol.
