# Issue draft — lib-112: std::set::set (constructor, from_range C++23)

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::set::set (constructor, from_range C++23)` under `-std=c++23 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-112/03-container-set-set/case.cpp:10:17: error: no matching constructor for call to 'std::set<int>(const std::from_range_t, std::vector<in

## Minimal repro (`repro_min.cpp`)
```cpp
#include <set>
#include <vector>
#include <ranges>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{3, 1, 2, 2};
  std::set<int> a(std::from_range, src);
  std::set<int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::set<int> c(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  printf("%zu %d %d %zu\n", a.size(), *a.begin(), *b.begin(), c.size());
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#256', '#265', '#267', '#10', '#29']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++23`.

## Known family
Matches existing issue #1633 — reference it, do not re-file.
