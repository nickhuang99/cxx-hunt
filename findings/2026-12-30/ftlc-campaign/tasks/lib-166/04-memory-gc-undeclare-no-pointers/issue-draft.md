# Issue draft — lib-166: std::undeclare_no_pointers

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::undeclare_no_pointers` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/04-memory-gc-undeclare-no-pointers/case.cpp:5:5: error: use of undeclared identifier 'declare_no_pointers'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main() {
    char buf[8];
    std::declare_no_pointers(buf, sizeof buf);
    std::undeclare_no_pointers(buf, sizeof buf);
    std::printf("ok\n");
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#1238', '#10', '#81', '#110', '#230']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.
