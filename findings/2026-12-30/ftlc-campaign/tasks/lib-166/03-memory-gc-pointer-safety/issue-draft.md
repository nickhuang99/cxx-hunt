# Issue draft — lib-166: std::pointer_safety

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::pointer_safety` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/03-memory-gc-pointer-safety/case.cpp:4:5: error: use of undeclared identifier 'pointer_safety'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main() {
    std::pointer_safety a = std::pointer_safety::relaxed;
    std::pointer_safety b = std::pointer_safety::strict;
    std::printf("diff=%d pref=%d\n", (int)(a != b), (int)std::pointer_safety::preferred != 0);
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#1238', '#10', '#140', '#230', '#542']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.
