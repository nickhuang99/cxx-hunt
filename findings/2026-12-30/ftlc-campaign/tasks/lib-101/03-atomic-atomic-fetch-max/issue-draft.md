# Issue draft — lib-101: std::atomic_fetch_max / atomic_fetch_max_explicit

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::atomic_fetch_max / atomic_fetch_max_explicit` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-101/03-atomic-atomic-fetch-max/case.cpp:4:11: error: use of undeclared identifier 'atomic_fetch_max'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int r = std::atomic_fetch_max(&a, 9);
  printf("%d %d\n", r, a.load()); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#277', '#328', '#704', '#121']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1622 — reference it, do not re-file.
