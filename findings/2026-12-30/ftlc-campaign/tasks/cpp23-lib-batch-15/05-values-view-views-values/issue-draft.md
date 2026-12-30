# Issue draft — `values_view` / `elements_view` accepted without the `view<V>` class-template constraint

**状态**：草稿。**查重**：`values_view` 0 条、`elements_view` 0 条、`elements_view+constraint` 0 条；`view+constraint` 命中 #1421/#1422/#1256/#1261/#1409 等（均不同） → 新草稿。
**版本**：ftlc 0.5.5，HEAD 04df8fc49ed8；gcc 16.2.0 / clang 23.1.7。-std=c++23 -O0，FTLC_NOCACHE=1。

## Minimal repro (`min/repro_values_view_nonview.cpp`)
```cpp
#include <ranges>
#include <map>
int main() {
  using VV = std::ranges::values_view<std::map<int, int>>;
  return sizeof(VV) > 0 ? 0 : 0;
}
```
## Actual vs expected
| compiler | compile rc |
|---|---|
| gcc 16.2.0 | 1 (constraint failure `view<_Vp>`, ranges:4706) |
| clang 23.1.7 | 1 (same) |
| **ftlc 0.5.5** | 0 (accepted) |

## Standard reference
cppreference `ranges/values_view.html`: `template<view R> using values_view = elements_view<R, 1>;` — the `view<R>`
class-template constraint must reject a non-view such as `std::map<int,int>`. ftlc: `using __ranges_values_view<V> = __ranges_elements_view<V, 1>;`
(`src/rt/prelude/ranges.hpp:3291`) with no `view<V>` constraint (elements_view at :685 is unconstrained).
