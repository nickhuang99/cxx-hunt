# Issue draft — adjacent_transform_view falsely models `common_range` for a non-common base (no sentinel type)

**状态**：草稿。**查重**：`adjacent_transform_view` 0、`adjacent_transform_view+common_range` 0；`common_range` 命中 #1367/#1368/#833（同 bug 类未列 adjacent_transform_view）→ 新草稿，引用 #833/#1367。
**版本**：ftlc 0.5.5，HEAD 04df8fc49ed8；gcc 16.2.0 / clang 23.1.7。-std=c++23 -O0，FTLC_NOCACHE=1。

## Minimal repro (`min/repro_adjacent_transform_sentinel_minus.cpp` + `min/noncommon_range.h`)
```cpp
#include <ranges>
#include <cstdio>
#include "noncommon_range.h"
int main() {
  int xs[4]{1, 2, 3, 4};
  NCRange r{xs, xs + 4};
  auto a = r | std::views::adjacent_transform<2>([](int x, int y) { return x + y; });
  std::printf("common=%d distinct=%d\n", (int)std::ranges::common_range<decltype(a)>,
              (int)!std::same_as<std::ranges::sentinel_t<decltype(a)>, std::ranges::iterator_t<decltype(a)>>);
}
```
## Actual vs expected
| compiler | stdout |
|---|---|
| gcc 16.2.0 | `common=0 distinct=1` |
| clang 23.1.7 | `common=0 distinct=1` |
| **ftlc 0.5.5** | `common=1 distinct=0` |

## Standard reference
cppreference `ranges/adjacent_transform_view/sentinel/operator-.html`: `end()` returns `sentinel<false>(inner_.end())` when InnerView is
not common_range; `adjacent_transform_view<V,F,N> models common_range whenever the underlying view V does`.
ftlc: built over `__adjacent_view` whose `end()` always returns `__adjacent_it<I,N>` (`src/rt/prelude/ranges.hpp:1397-1411`).
