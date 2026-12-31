# Issue draft — lib-109: std::breakpoint_if_debugging

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::breakpoint_if_debugging` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/13-utility-breakpoint-if-debugging/case.cpp:2:13: error: use of undeclared identifier 'breakpoint_if_debugging' ; gcc/clang linked with -lstdc++exp (libstdc++exp static lib required for C++26 <debugging>/locale::encoding)

## Minimal repro (`repro_min.cpp`)
```cpp
#include <debugging>
int main(){ std::breakpoint_if_debugging(); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#1233', '#58', '#89', '#162']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.
