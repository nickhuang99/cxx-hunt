# Issue draft — chunk_view falsely models `common_range` (non-common forward base) and its inner block falsely models `sized_range` (bidirectional base)

**状态**：草稿（HP 复核后才提）。**查重**：见 `dedup-search.txt` — `chunk_view` 0 条、`chunk_view common_range` 0 条；
`common_range` 命中 #833（open，未列 chunk_view）→ 同 bug 类，新草稿引用 #833。

**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。gcc 16.2.0 / clang 23.1.7（libstdc++ 16.2.0 头）。`-std=c++23 -O0`，`FTLC_NOCACHE=1`。
**类别**：标准库 concept 建模（P2442R1 / [range.chunk.view.fwd]、[range.chunk.fwd.iter]，C++23）。

## Minimal repro A — `common_range` (`min/repro_chunk_common_range.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2, 3, 4};
  auto fl = std::views::filter(v, [](int x) { return x > 0; });
  auto ch = std::views::chunk(fl, 2);
  std::printf("common=%d sized=%d\n", (int)std::ranges::common_range<decltype(ch)>,
              (int)std::ranges::sized_range<decltype(ch)>);
  return 0;
}
```
| compiler | compile rc | run output |
|---|---|---|
| gcc 16.2.0 | 0 | `common=0 sized=0` |
| clang 23.1.7 | 0 | `common=0 sized=0` |
| **ftlc 0.5.5** | 0 | `common=1 sized=0` |

[range.chunk.view.fwd] `end()`: returns `iterator(this, end)` only if `common_range<V> && sized_range<V>` or
`common_range<V> && !bidirectional_range<V>`; otherwise `default_sentinel`. A filter_view is forward but not common
→ sentinel → `common_range<chunk_view>` must be false. ftlc `__chunk_view::end()` (src/rt/prelude/ranges.hpp:1440-1446)
always returns `__chunk_it<I>`.

## Minimal repro B — inner block `sized_range` (`min/repro_chunk_inner_sized.cpp`)
```cpp
#include <ranges>
#include <list>
#include <cstdio>
int main() {
  std::list<int> l{1, 2, 3, 4, 5};
  auto ch = std::views::chunk(l, 2);
  auto inner = ch.front();
  std::printf("inner_sized=%d\n", (int)std::ranges::sized_range<decltype(inner)>);
  return 0;
}
```
| compiler | compile rc | run output |
|---|---|---|
| gcc 16.2.0 | 0 | `inner_sized=0` |
| clang 23.1.7 | 0 | `inner_sized=0` |
| **ftlc 0.5.5** | 0 | `inner_sized=1` |

[range.chunk.fwd.iter] `value_type = decltype(views::take(subrange(current_, end_), n_))`; the subrange over a
`std::list` iterator pair is `subrange_kind::unsized` (`sized_sentinel_for<list::iterator, list::iterator>` is false),
so `views::take` over it is not sized. ftlc's `__chunk_it` (`__chunk_it<I> = __stride_it<I, true>`) models size()
unconditionally for bidirectional iterators.

## Standard reference
- ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/range.chunk.view.fwd.html`, `range.chunk.fwd.iter.html`
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/chunk_view.html`
- Related: #833.
