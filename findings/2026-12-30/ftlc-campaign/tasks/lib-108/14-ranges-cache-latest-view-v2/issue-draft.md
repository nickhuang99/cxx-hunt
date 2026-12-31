# Issue draft — lib-108: std::ranges::cache_latest_view

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::ranges::cache_latest_view` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-108/14-ranges-cache-latest-view-v2/case.cpp:4:45: error: use of undeclared identifier 'ranges'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}; std::ranges::cache_latest_view v(a); std::printf("%zu\n", (size_t)v.size()); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#19', '#914', '#1256', '#1258']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1354 — reference it, do not re-file.
