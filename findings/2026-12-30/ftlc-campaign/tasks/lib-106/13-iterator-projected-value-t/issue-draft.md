# Issue draft — lib-106: std::projected_value_t

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::projected_value_t` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-106/13-iterator-projected-value-t/case.cpp:3:13: error: use of undeclared identifier 'projected_value_t'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <iterator>
#include <cstdio>
int main(){ std::projected_value_t<int*, std::identity> x{}; (void)x; std::printf("ok\n"); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#1258', '#18', '#32', '#53']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1623 — reference it, do not re-file.
