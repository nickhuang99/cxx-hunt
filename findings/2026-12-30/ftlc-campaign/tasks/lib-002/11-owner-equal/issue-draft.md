# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: see cmd.txt

## Minimal repro
```cpp
#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1), q = p, r = std::make_shared<int>(1);
  std::owner_equal eq;
  printf("%d %d\n", (int)eq(p, q), (int)eq(p, r)); }
```

## Observed (result.txt)
```
# 11-owner-equal -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++26 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=fa1c53cfad89 out='1 0\n'
run clang rc=0 md5=fa1c53cfad89 out='1 0\n'
ftlc  cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/11-owner-equal/case.cpp:4:3: error: use of undeclared identifier 'owner_equal'"

verdict=DIFF
```

## Why
std::owner_hash / std::owner_equal (P1901R2) are not provided in <memory>

## Dedup
dedup-search.txt -> no duplicate found (HP re-check before filing).
