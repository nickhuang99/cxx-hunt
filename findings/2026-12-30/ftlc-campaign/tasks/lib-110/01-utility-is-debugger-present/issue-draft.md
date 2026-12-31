# Issue draft — lib-110: std::is_debugger_present

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::is_debugger_present` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-110/01-utility-is-debugger-present/case.cpp:3:38: error: use of undeclared identifier 'is_debugger_present' ; gcc/clang linked with -lstdc++exp (libstdc++exp static lib required for C++26 <debugging>/locale::encoding)

## Minimal repro (`repro_min.cpp`)
```cpp
#include <debugging>
#include <cstdio>
int main(){ std::printf("%d\n", (int)std::is_debugger_present()); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#51', '#1233', '#1257', '#58']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.
