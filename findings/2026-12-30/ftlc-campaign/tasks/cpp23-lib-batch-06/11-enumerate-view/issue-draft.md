# Issue draft — enumerate_view falsely models `common_range` for a non-sized forward base

**状态**：草稿（HP 复核后才提）。**查重**：见 `dedup-search.txt` — `enumerate_view` 0 条、`enumerate common_range` 0 条；
`common_range` 命中 #833（open：`split_view`, `filter_view`, `join_view` falsely model common_range/bidirectional_range）——
同 bug 类但未列 enumerate_view → 新草稿，正文引用 #833。

**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。gcc 16.2.0 / clang 23.1.7（libstdc++ 16.2.0 头）。`-std=c++23 -O0`，`FTLC_NOCACHE=1`。
**类别**：标准库 concept 建模（P2164R9 / [range.enumerate.view]，C++23）。

## Minimal repro (`min/repro_enumerate_common_range.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2, 3, 4};
  auto fl = std::views::filter(v, [](int x) { return x > 0; });
  auto e = std::views::enumerate(fl);
  std::printf("common=%d\n", (int)std::ranges::common_range<decltype(e)>);
  return 0;
}
```

## Actual vs expected
| compiler | compile rc | run output |
|---|---|---|
| gcc 16.2.0 | 0 | `common=0` |
| clang 23.1.7 | 0 | `common=0` |
| **ftlc 0.5.5** | 0 | `common=1` |

## Standard reference
[range.enumerate.view] (ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/range.enumerate.view.html`, cppreference `cpp/ranges/enumerate_view.html`):
```cpp
constexpr auto end() requires (!simple-view<V>) {
  if constexpr (forward_range<V> && common_range<V> && sized_range<V>)
    return iterator<false>(ranges::end(base_), ranges::distance(base_));
  else
    return sentinel<false>(ranges::end(base_));
}
```
`filter_view<vector<int>, P>` is forward but neither common nor sized, so `end()` must return `sentinel`, and
`common_range` must be false. ftlc's `__enumerate_view::end()` (src/rt/prelude/ranges.hpp:1128-1136) returns
`__enumerate_it<I, K>` unconditionally → `begin()` and `end()` have the same type.

Related: #833 (same class for split_view/filter_view/join_view).
