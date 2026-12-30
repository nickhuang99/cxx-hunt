# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++26: std::atomic_fetch_max / std::atomic_fetch_min (and atomic_ref::fetch_max/min) missing (P0493R5)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: see cmd.txt

## Minimal repro
```cpp
#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int r = std::atomic_fetch_min(&a, 2);
  int r2 = std::atomic_fetch_min_explicit(&a, 1, std::memory_order_acq_rel);
  printf("%d %d %d\n", r, r2, a.load()); }
```

## Observed (result.txt)
```
# 15-atomic-fetch-min -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++26 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=f248b7132d68 out='5 2 1\n'
run clang rc=0 md5=f248b7132d68 out='5 2 1\n'
ftlc  cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/15-atomic-fetch-min/case.cpp:4:11: error: use of undeclared identifier 'atomic_fetch_min'"

verdict=DIFF
```

## Why
free function std::atomic_fetch_max / std::atomic_fetch_min (P0493R5) are missing

## Dedup
dedup-search.txt -> no duplicate found (HP re-check before filing).
