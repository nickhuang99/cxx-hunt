# Draft issue — cartesian_product_view::iterator lacks operator==(iterator, default_sentinel_t)

**Repo**: rysana-os/ftlc | **Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8 | **Flags**: `-std=c++23 -O0`

### Summary
C++23 [range.cartesian.iterator] (P2374R4 / P2540R1) requires
`friend constexpr bool operator==(const /*iterator*/& x, std::default_sentinel_t);`
(for an iterator whose first range is input-only the sentinel comparison is the ONLY way to detect end).
ftlc's `__cprod_it` (src/rt/prelude/ranges.hpp:1242-1303) only defines iterator-vs-iterator `operator==`/`operator!=`;
comparing with `std::default_sentinel` fails to compile. gcc 16.2.0 and clang 23.1.7 accept and give the same output.

### Minimal repro (`min/repro_cpv_sentinel.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> a{1,2}; std::string b="xy";
  auto cp = std::views::cartesian_product(a, b);
  int n = 0;
  for (auto it = cp.begin(); it != std::default_sentinel; ++it) ++n;
  std::printf("n=%d\n", n);
  return 0;
}
```

### Actual vs expected (`-std=c++23 -O0`)
| compiler | compile rc | run | stdout |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `n=4` |
| clang 23.1.7 (libstdc++ 16.2.0 headers) | 0 | 0 | `n=4` |
| **ftlc 0.5.5** | **1** | n/a | `error: invalid operands '__cprod_it<int*, char*>' and 'std::default_sentinel_t' to binary 'operator!='` |

### Standard reference
- C++23 [range.cartesian.iterator] operator==(iterator, default_sentinel_t) — cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/cartesian_product_view/iterator/operator_cmp.html`.

### Dedup (see dedup-search.txt)
- `cartesian_product_view iterator` → 0; `cartesian_product default_sentinel` → 0; `cprod_it` → 0.
- Related but different root cause: #1397 (class template not nameable), #804 (input-only first range consumed twice), #1366 (elements_of not nameable).
