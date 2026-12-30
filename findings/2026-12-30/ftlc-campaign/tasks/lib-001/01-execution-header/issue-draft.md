# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++: a constrained placeholder (`std::X auto`) whose concept-id is not declared is accepted

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: see cmd.txt

## Minimal repro
```cpp
#include <execution>
#include <cstdio>
int main(){ std::execution::scheduler auto* p = nullptr; (void)p; printf("ok\n"); }
```

## Observed (result.txt)
```
# 01-execution-header -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++26 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=1 clang_cc=1 ftlc_cc=0
gcc   cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-001/01-execution-header/case.cpp:3:29: error: 'scheduler' is not a member of 'std::execution'"
clang cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-001/01-execution-header/case.cpp:3:29: error: no type named 'scheduler' in namespace 'std::execution'"
run ftlc  rc=0 md5=eff5bc1ef8ec out='ok\n'

verdict=DIFF
```

## Why
unknown concept-id in a placeholder type constraint is not diagnosed; also `std::execution::scheduler auto p = nullptr;` compiles even though std::execution has no `scheduler` concept in gcc/clang

## Dedup
dedup-search.txt -> no duplicate found (HP re-check before filing).
