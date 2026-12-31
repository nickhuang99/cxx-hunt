# Issue draft — lib-102: std::hash<std::chrono::year_month_day_last>

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::hash<std::chrono::year_month_day_last>` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-102/19-chrono-year-month-day-last-hash/case.cpp:5:47: error: std::hash has no specialization for 'std::chrono::year_month_day_last'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <chrono>
#include <cstdio>
#include <unordered_set>
int main(){ std::chrono::year_month_day_last d{std::chrono::year{2024}, std::chrono::month_day_last{std::chrono::month{2}}};
  std::hash<std::chrono::year_month_day_last> h;
  auto a = h(d), b = h(d);
  std::unordered_set<std::chrono::year_month_day_last, std::hash<std::chrono::year_month_day_last>> s;
  s.insert(d); s.insert(d);
  printf("%d %zu\n", (int)(a == b), s.size()); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#24', '#27', '#28', '#36']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1342 — reference it, do not re-file.
