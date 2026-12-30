# Issue draft — adjacent_view falsely models `common_range` for a non-common base (no sentinel type)

**状态**：草稿。**查重**：见 `dedup-search.txt` — `adjacent_view` 0、`adjacent_view+common_range` 0、`adjacent+sentinel` 0；`common_range` 命中 #1367/#1368/#833（同 bug 类未列 adjacent_view）→ 新草稿，引用 #833/#1367。
**版本**：ftlc 0.5.5，HEAD 04df8fc49ed8；gcc 16.2.0 / clang 23.1.7。-std=c++23 -O0，FTLC_NOCACHE=1。

## Minimal repro (`min/repro_adjacent_sentinel_minus.cpp` + `min/noncommon_range.h`)
```cpp
#include <ranges>
#include <cstdio>
#include "noncommon_range.h"   // NCRange: random-access, sized, non-common forward range
int main() {
  int xs[4]{1, 2, 3, 4};
  NCRange r{xs, xs + 4};
  auto a = r | std::views::adjacent<2>;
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
cppreference `ranges/adjacent_view/end.html`: `end()` returns `sentinel<false>(ranges::end(base_))` when the base is not
common_range; `adjacent_view<V,N> models common_range whenever the underlying view V does` (i.e. only then).
ftlc: `__adjacent_view::end()` (`src/rt/prelude/ranges.hpp:1397-1411`) always returns `__adjacent_it<I,N>`.
