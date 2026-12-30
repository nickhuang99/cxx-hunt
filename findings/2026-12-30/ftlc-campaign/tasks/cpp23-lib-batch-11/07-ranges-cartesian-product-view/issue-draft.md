# Issue draft (candidate bug — HP must reproduce before filing)

**Title**: `C++23: std::ranges::cartesian_product_view is not a nameable type (adaptor works, class template missing)`

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0`

## Summary
[range.cartesian.view] (P2374R4 / P2540R1) defines the public class template
`std::ranges::cartesian_product_view<First, Vs...>` with a CTAD guide
`template<class R, class... Vs> cartesian_product_view(R&&, Vs&&...) -> cartesian_product_view<views::all_t<R>, views::all_t<Vs>...>`.
`std::views::cartesian_product(a, b)` works 3-way in ftlc (case.cpp md5 `c27a5eb611bdf4b50dd7becb30f6376c`), but the type
name is absent: `std::ranges::cartesian_product_view v(a, b);` → `use of undeclared identifier 'ranges'`.
Same class as #1366 (elements_of not nameable).

## Minimal repro (repro_min.cpp)
```cpp
#include <ranges>
#include <vector>
int main() { std::vector<int> a{1}, b{2}; std::ranges::cartesian_product_view v(a, b); (void)v; return 0; }
```
## Actual vs expected (`-std=c++23 -O0`)
| compiler | cc |
|---|---|
| gcc 16.2.0 | 0 |
| clang 23.1.7 (gcc16 headers) | 0 |
| **ftlc 0.5.5** | **1** (`error: use of undeclared identifier 'ranges'`) |

## Standard reference
- ISO C++23 [range.cartesian.view], local `/mnt/sda3/diabloforum/cxx-2026-12-02/range.cartesian.view.html`;
- cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/cartesian_product_view.html`.

## Dedup
See dedup-search.txt — #804 is a runtime-consumption bug, not this; no duplicate.
