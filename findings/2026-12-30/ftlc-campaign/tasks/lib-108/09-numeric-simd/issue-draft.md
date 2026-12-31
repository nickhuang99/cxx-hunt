# Issue draft — lib-108: std::simd (data-parallel types)

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::simd (data-parallel types)` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=1
- ftlc cc=1
- note: gcc=0 clang=1 ftlc=1 (compiler disagreement) ; gcc:  | clang: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-108/09-numeric-simd/case.cpp:3:18: error: no member named 'simd' in namespace 'std' | ftlc: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-108/09-numeric-simd/case.cpp:1:2: error: 'simd' file not found

## Minimal repro (`repro_min.cpp`)
```cpp
#include <simd>
#include <cstdio>
int main(){ std::simd::vec<int, 4> a(1); std::simd::vec<int, 4> b = a + a;
  printf("%d\n", (int)b[0]); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#279', '#937', '#1207', '#1212']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #937 — reference it, do not re-file.
