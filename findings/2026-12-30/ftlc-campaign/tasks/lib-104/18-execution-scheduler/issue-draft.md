# Issue draft — lib-104: std::execution::scheduler concept

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::execution::scheduler concept` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=1
- clang cc=1
- ftlc cc=0
- note: gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-104/18-execution-scheduler/case.cpp:3:55: error: 'scheduler' is not a member of 'std::execution' | clang: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-104/18-execution-scheduler/case.cpp:3:55: error: no member named 'scheduler' in namespace 'std::execution'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <execution>
#include <cstdio>
template <class S> concept is_sched = std::execution::scheduler<S>;
struct Never {};
int main(){ printf("never=%d\n", (int)is_sched<Never>); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#109', '#121', '#147', '#170']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1620 — reference it, do not re-file.
