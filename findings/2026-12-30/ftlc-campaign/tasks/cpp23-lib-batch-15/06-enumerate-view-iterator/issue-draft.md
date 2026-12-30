# Issue draft — `enumerate_view::iterator` lacks the `base()` member (C++23)

**状态**：草稿。**查重**：`enumerate_view` 1 条（#1367，common_range，无关）；`enumerate_view+iterator` 1 条（#1367）；`iterator+base` 15 条无一关于 enumerate_view::iterator::base → 新草稿。
**版本**：ftlc 0.5.5，HEAD 04df8fc49ed8；gcc 16.2.0 / clang 23.1.7。-std=c++23 -O0，FTLC_NOCACHE=1。

## Minimal repro (`min/repro_enumerate_iterator_base.cpp`)
```cpp
#include <ranges>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 3};
  auto e = std::views::enumerate(v);
  auto it = e.begin();
  return *it.base() - 1;
}
```
## Actual vs expected
| compiler | compile rc | run |
|---|---|---|
| gcc 16.2.0 | 0 | 0 |
| clang 23.1.7 | 0 | 0 |
| **ftlc 0.5.5** | 1 | — |

ftlc error: `error: no member function named 'base' in '__enumerate_it<std::string*, true>'`.
Also `it->second` (operator->) is rejected by ftlc (`member reference type ... is not a pointer`), which matches gcc/clang
(no operator-> in the standard either) — not part of this issue.

## Standard reference
cppreference `ranges/enumerate_view/iterator/base.html` (C++23): `constexpr const ranges::iterator_t<Base>& base() const & noexcept;`
ftlc: `__enumerate_it` (`src/rt/prelude/ranges.hpp:1100-1126`) has `index()` but no `base()`.
