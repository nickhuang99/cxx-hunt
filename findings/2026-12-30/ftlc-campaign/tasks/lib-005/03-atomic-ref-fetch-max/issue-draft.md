# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++26: std::atomic_fetch_max / std::atomic_fetch_min (and atomic_ref::fetch_max/min) missing (P0493R5)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: see cmd.txt

## Minimal repro
```cpp
#include <atomic>
#include <cstdio>
int main(){ int x = 4;
  std::atomic_ref<int> r(x);
  int old = r.fetch_max(10, std::memory_order_relaxed);
  printf("%d %d\n", old, x); }
```

## Observed (result.txt)
```
# 03-atomic-ref-fetch-max -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++26 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=cfc6d50c1e3e out='4 10\n'
run clang rc=0 md5=cfc6d50c1e3e out='4 10\n'
ftlc  cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/03-atomic-ref-fetch-max/case.cpp:5:15: error: no member function named 'fetch_max' in 'std::atomic_ref<int>'"

verdict=DIFF
```

## Why
std::atomic_ref<T>::fetch_max missing (P0493R5)

## Dedup
dedup-search.txt -> no duplicate found (HP re-check before filing).
