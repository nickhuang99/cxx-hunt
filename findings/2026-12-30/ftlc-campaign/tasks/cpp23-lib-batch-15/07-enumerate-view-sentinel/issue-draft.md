# Issue draft — enumerate_view falsely models `common_range` for a non-sized forward base

**状态**：**known #1367, no new issue**（查重命中 open #1367 完全同题，见 `dedup-search.txt`）。
**版本**：ftlc 0.5.5，HEAD 04df8fc49ed8；gcc 16.2.0 / clang 23.1.7。-std=c++23 -O0，FTLC_NOCACHE=1。

## Minimal repro (`min/repro_enumerate_common_range.cpp`)
```cpp
#include <ranges>
#include <forward_list>
#include <cstdio>
int main() {
  std::forward_list<int> fl{1, 2, 3, 4};
  auto f = fl | std::views::filter([](int x) { return x > 0; });
  auto e = std::views::enumerate(f);
  std::printf("common=%d\n", (int)std::ranges::common_range<decltype(e)>);
}
```
## Actual vs expected
| gcc | clang | ftlc |
|---|---|---|
| `common=0` | `common=0` | `common=1` (= #1367) |

## Note on this batch's case
The 07 case.cpp (sentinel op== / op- via `NCRange` sized non-common base) agrees 3-way on all values
(`dist=5 001 5 -5 ...`); the only DIFF is the `distinct=`/`common=` probe printed by the case, which is the #1367 issue.
