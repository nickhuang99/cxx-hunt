# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: see cmd.txt

## Minimal repro
```cpp
#include <memory>
#include <unordered_set>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(5);
  std::unordered_set<std::shared_ptr<int>, std::owner_hash, std::owner_equal> s;
  s.insert(p); s.insert(p);
  printf("n=%zu\n", s.size()); }
```

## Observed (result.txt)
```
# 10-owner-hash -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++26 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=9fe7a205651d out='n=1\n'
run clang rc=0 md5=9fe7a205651d out='n=1\n'
ftlc  cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-002/10-owner-hash/case.cpp:5:49: error: 'std::owner_hash' does not name a type"

verdict=DIFF
```

## Why
std::owner_hash / std::owner_equal (P1901R2) are not provided in <memory>

## Dedup
dedup-search.txt -> no duplicate found (HP re-check before filing).
