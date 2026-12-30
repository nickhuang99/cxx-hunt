# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++: a constrained placeholder (`std::X auto`) whose concept-id is not declared is accepted

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: see cmd.txt

## Minimal repro
```cpp
#include <execution>
#include <cstdio>
template <class S> concept is_sched = std::execution::scheduler<S>;
struct Never {};
int main(){ printf("never=%d\n", (int)is_sched<Never>); }
```

## Observed (result.txt)
```
# 02-execution-scheduler -- three-way results
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++26 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

-- case.cpp
compile: gcc_cc=1 clang_cc=1 ftlc_cc=0
gcc   cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-001/02-execution-scheduler/case.cpp:3:55: error: 'scheduler' is not a member of 'std::execution'"
clang cc=1 err="/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-001/02-execution-scheduler/case.cpp:3:55: error: no member named 'scheduler' in namespace 'std::execution'"
run ftlc  rc=0 md5=890814c4442a out='never=0\n'

verdict=DIFF
```

## Why
same root cause as lib-001/01-execution-header: `template <class S> concept is_sched = std::execution::scheduler<S>;` is accepted by ftlc even though std::execution::scheduler does not exist

## Dedup
dedup-search.txt -> no duplicate found (HP re-check before filing).
