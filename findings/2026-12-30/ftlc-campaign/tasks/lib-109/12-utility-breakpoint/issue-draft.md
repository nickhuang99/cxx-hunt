# Issue draft — lib-109: std::breakpoint

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::breakpoint` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/12-utility-breakpoint/case.cpp:3:13: error: use of undeclared identifier 'breakpoint' ; gcc/clang linked with -lstdc++exp (libstdc++exp static lib required for C++26 <debugging>/locale::encoding)

## Minimal repro (`repro_min.cpp`)
```cpp
#include <debugging>
#include <cstdio>
int main(){ std::breakpoint(); printf("ok\n"); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#1233', '#58', '#89', '#162']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.
