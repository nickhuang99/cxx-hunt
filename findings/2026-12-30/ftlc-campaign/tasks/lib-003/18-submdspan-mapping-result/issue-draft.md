# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++26: std::submdspan_mapping_result is missing from <mdspan> (P2630R4)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: see cmd.txt

## Minimal repro
```cpp
#include <mdspan>
#include <cstdio>
int main(){ std::submdspan_mapping_result<std::layout_right::mapping<std::extents<int,2,2>>> r{};
  printf("%zu\n", r.offset); }
```

## Observed (result.txt)
```
# 18-submdspan-mapping-result -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++26 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=897316929176 out='0\n'
run clang rc=0 md5=897316929176 out='0\n'
ftlc  cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-003/18-submdspan-mapping-result/case.cpp:3:13: error: use of undeclared identifier 'submdspan_mapping_result'"

verdict=DIFF
```

## Why
std::submdspan_mapping_result struct missing

## Dedup
dedup-search.txt -> no duplicate found (HP re-check before filing).
