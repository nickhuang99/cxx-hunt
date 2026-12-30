# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++26: std::projected_value_t (P2538R1) is missing from <iterator>

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: see cmd.txt

## Minimal repro
```cpp
#include <iterator>
#include <functional>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same_v<std::projected_value_t<int*, std::identity>, int>); }
```

## Observed (result.txt)
```
# 06-projected-value-t -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++26 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=b026324c6904 out='1\n'
run clang rc=0 md5=b026324c6904 out='1\n'
ftlc  cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-003/06-projected-value-t/case.cpp:4:53: error: 'std::projected_value_t' does not name a type"

verdict=DIFF
```

## Why
std::projected_value_t alias template missing

## Dedup
dedup-search.txt -> no duplicate found (HP re-check before filing).
