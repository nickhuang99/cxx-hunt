# Issue draft — lib-106: std::locale::encoding

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::locale::encoding` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-106/15-locale-locale-encoding-v2/case.cpp:3:39: error: no member function named 'encoding' in 'std::locale' ; gcc/clang linked with -lstdc++exp (libstdc++exp static lib required for C++26 <debugging>/locale::encoding)

## Minimal repro (`repro_min.cpp`)
```cpp
#include <locale>
#include <cstdio>
int main(){ std::locale l; auto e = l.encoding();
  printf("[%s]\n", e.name()); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#279', '#18', '#20', '#22']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.
