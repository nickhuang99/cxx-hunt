# Issue draft — lib-103: std::hash<std::chrono::year_month_weekday_last>

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::hash<std::chrono::year_month_weekday_last>` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-103/04-chrono-year-month-weekday-last-hash/case.cpp:5:3: error: use of undeclared identifier 'hash'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_weekday_last d{year{2024}, month{6}, weekday_last{weekday{4}}};
  std::hash<year_month_weekday_last> h;
  printf("%d\n", (int)(h(d) == h(d))); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#730', '#768', '#778', '#112']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1342 — reference it, do not re-file.
