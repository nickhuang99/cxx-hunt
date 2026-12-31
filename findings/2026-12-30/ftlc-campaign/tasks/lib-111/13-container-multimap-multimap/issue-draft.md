# Issue draft — lib-111: std::multimap::multimap (constructor, from_range C++23)

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::multimap::multimap (constructor, from_range C++23)` under `-std=c++23 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-111/13-container-multimap-multimap/case.cpp:10:27: error: no matching constructor for call to 'std::multimap<int, int>(const std::from_ran

## Minimal repro (`repro_min.cpp`)
```cpp
#include <map>
#include <vector>
#include <utility>
#include <functional>
#include <cstdio>
int main(){
  std::vector<std::pair<int, int>> src{{2, 20}, {1, 10}, {2, 21}};
  std::multimap<int, int> a(std::from_range, src);
  std::multimap<int, int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::multimap<int, int> c(std::from_range, src, std::less<int>{}, std::allocator<std::pair<const int, int>>{});
  printf("%zu %zu %d %zu\n", a.size(), a.count(2), b.begin()->first, c.size());
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#54', '#113', '#196', '#256', '#265']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++23`.

## Known family
Matches existing issue #1633 — reference it, do not re-file.
