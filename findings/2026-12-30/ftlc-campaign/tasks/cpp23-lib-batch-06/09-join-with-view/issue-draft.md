# Issue draft (NOT a new issue) — views::join_with is not a view (known #803)

**状态**：已知重复，**不开新 issue**。**known #803**（open）：
`std::views::join_with` is not a view and eagerly materializes/evaluates its source
(`__join_with_view` not registered in `__ftl_is_view`, ranges.hpp:2140-2155).

**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。gcc 16.2.0 / clang 23.1.7（libstdc++ 16.2.0 头）。`-std=c++23 -O0`，`FTLC_NOCACHE=1`。

## Re-confirmation in this batch (`min/repro_join_with_view_concept.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<std::vector<int>> vv{{1, 2}, {3}};
  auto j = vv | std::views::join_with(0);
  std::printf("view=%d\n", (int)std::ranges::view<decltype(j)>);
  return 0;
}
```
| compiler | compile rc | run output |
|---|---|---|
| gcc 16.2.0 | 0 | `view=1` |
| clang 23.1.7 | 0 | `view=1` |
| **ftlc 0.5.5** | 0 | `view=0` |

Also: passing `vv | views::join_with(0)` to `template <std::ranges::view V> int count(V)` fails to compile in ftlc
(`probe_join_with_view_concept.cpp` / earlier probe), while gcc/clang accept.
Main case `case.cpp` prints the right values 3-way (`[ab-cd-ef] n=5 s2=x--y s3=a,b,c`), so only the concept modeling differs.
No new issue — evidence attached for #803.
