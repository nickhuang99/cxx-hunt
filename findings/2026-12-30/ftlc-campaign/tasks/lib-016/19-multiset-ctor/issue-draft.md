# Issue draft — same root cause as ../17-set-ctor/issue-draft.md

**Title**: std::set/multiset/map/multimap: the 4-argument `(std::from_range, R&&, const Compare&, const Allocator&)` constructor is missing (C++23 P1206R7) — `multiset` instance

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8 ; `-std=c++23 -O0`

## Minimal repro
```cpp
// same family as 17-set-ctor: multiset(from_range_t, R&&, const Compare&, const Allocator&)
#include <set>
#include <vector>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{2, 1, 2};
  std::multiset<int> ms(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  std::printf("%zu\n", ms.size());
}
```

## Observed
```
# repro_min.cp — three-way re-run (-std=c++23 -O0)
gcc_cc=0 run_rc=0 md5=6d7fce9fee47 out='3\n'
clang_cc=0 run_rc=0 md5=6d7fce9fee47 out='3\n'
ftlc_cc=1 err="/home/nick/workspace/01a2c6a1-6914-71f2-8f96-807b54244873/findings/2026-12-30/ftlc-campaign/tasks/lib-016/19-multiset-ctor/repro_min.cpp:8:22: error: no matching constructor for call to 'std::multiset"
```
gcc 16.2.0 / clang 23.1.7: cc=0; ftlc 0.5.5: cc=1 `no matching constructor for call to 'std::multiset<int>…'`.

## Why / Dedup
See ../17-set-ctor/issue-draft.md (map_set.hpp:1270/1273) and dedup-search.txt. File ONE family issue.
