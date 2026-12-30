# Issue draft — `enumerate_view::iterator` lacks the nested `iterator_concept` / `iterator_category` typedefs (C++23, P2164R9)

**状态**：草稿（HP 复核后才提）。**查重**：`enumerate_view` 3 条（#1521 base() 缺失、#1367 common_range、#1522 slide/adjacent common_range）都不涉嵌套类型；`enumerate_view+iterator_concept` / `+iterator_category` / `iterator_concept+enumerate` 均 0 → 新草稿。
**版本**：ftlc 0.5.5 (x64-linux)，HEAD 04df8fc49ed8；gcc 16.2.0 / clang 23.1.7。-std=c++23 -O0，FTLC_NOCACHE=1。

## Minimal repro (`min/repro_enumerate_iterator_concept.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2, 3};
  auto e = std::views::enumerate(v);
  using I = std::ranges::iterator_t<decltype(e)>;
  std::printf("concept=%d category=%d\n",
              (int)requires { typename I::iterator_concept; },
              (int)requires { typename I::iterator_category; });
}
```
## Actual vs expected
| compiler | compile rc | stdout |
|---|---|---|
| gcc 16.2.0 | 0 | `concept=1 category=1` |
| clang 23.1.7 (gcc16 headers) | 0 | `concept=1 category=1` |
| **ftlc 0.5.5** | 0 | `concept=0 category=0` |

## Standard reference
cppreference local mirror `en/cpp/ranges/enumerate_view/iterator.html` → Member types:
- `iterator_concept`: `std::random_access_iterator_tag` if Base models random_access_range, else bidirectional/forward/input tag.
- `iterator_category`: `std::input_iterator_tag`.
ftlc: `__enumerate_it` (`src/rt/prelude/ranges.hpp:1100-1126`) defines `value_type`, `difference_type` but neither `iterator_concept` nor `iterator_category` (it sets the internal `__ftl_ra_v`/`__ftl_in1_v` flags instead).
Consequence: the iterator still satisfies `std::random_access_iterator` on ftlc (concept dispatch works), but generic code that names `I::iterator_concept` / `I::iterator_category` (e.g. `std::iterator_traits`, tag-dispatch overloads) fails to compile on ftlc.
