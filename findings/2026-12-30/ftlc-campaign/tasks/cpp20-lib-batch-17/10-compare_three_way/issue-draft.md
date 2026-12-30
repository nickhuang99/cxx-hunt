# C++20: `std::compare_three_way` accepted as a `std::sort` comparator because ordering types convert to `bool`

**Status**: SAME root cause as the `05-strong_ordering/issue-draft.md` draft (comparison category types implicitly convert to `bool`). This is the downstream consequence for `std::compare_three_way`.

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp`)

```cpp
#include <compare>
#include <algorithm>
#include <vector>
int main() {
  std::vector<int> v{3, 1, 2};
  std::sort(v.begin(), v.end(), std::compare_three_way{});
  return 0;
}
```

| compiler | compile rc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `stl_algo.h:1781:21: error: could not convert 'std::compare_three_way::operator()<...>' from 'strong_ordering' to 'bool'` |
| clang 23.1.7 | 1 | `stl_heap.h:236:8: error: no viable conversion from 'strong_ordering' to 'bool'` |
| **ftlc 0.5.5** | **0** | accepted; binary runs and prints `213` (sorts with a non-bool comparator) |

## Standard basis

- ISO C++20 [cmp.categories]: comparison category types define no conversion to `bool`; `std::compare_three_way::operator()` returns `strong_ordering`/`weak_ordering`/`partial_ordering`, which is not contextually convertible to `bool`, so `std::sort`'s `Compare` requires-bool is violated.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/compare_three_way.html`.

## Dedup

See `dedup-search.txt` → 0. Fold into the single new issue with 05.
