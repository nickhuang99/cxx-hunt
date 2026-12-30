# Issue draft — slide_view falsely models `common_range` for a non-common (non-sized) forward base

**状态**：草稿（HP 复核后才提）。**查重**：见 `dedup-search.txt` — `slide_view` 0 条、`slide_view+sentinel` 0 条；
`common_range` 命中 #1367 (enumerate_view)、#1368 (chunk_view)、#833 (split/filter/join) — 同 bug 类未列 slide_view → 新草稿，引用 #833/#1367。
**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8；gcc 16.2.0 / clang 23.1.7。-std=c++23 -O0，FTLC_NOCACHE=1。

## Minimal repro (`min/repro_slide_common_range.cpp` + `min/noncommon_range.h`)
```cpp
#include <ranges>
#include <cstdio>
#include "noncommon_range.h"   // FwdRange: forward, non-common, non-sized (distinct sentinel type)
int main() {
  int xs[4]{1, 2, 3, 4};
  FwdRange r{xs, xs + 4};
  auto s = r | std::views::slide(2);
  std::printf("common=%d\n", (int)std::ranges::common_range<decltype(s)>);
}
```
## Actual vs expected
| compiler | compile rc | stdout |
|---|---|---|
| gcc 16.2.0 | 0 | `common=0` |
| clang 23.1.7 (gcc16 headers) | 0 | `common=0` |
| **ftlc 0.5.5** | 0 | `common=1` |

## Standard reference
cppreference local mirror `en/cpp/ranges/slide_view/end.html`: `end()` returns `sentinel(ranges::end(base_))` when the base is
neither slide-caches-nothing (sized) / slide-caches-last (bidirectional common) nor common_range; `common_range` must be false.
ftlc: `__slide_view::end()` (`src/rt/prelude/ranges.hpp:1591-1620`) always returns `__slide_it<I>` — same iterator type as `begin()`.
