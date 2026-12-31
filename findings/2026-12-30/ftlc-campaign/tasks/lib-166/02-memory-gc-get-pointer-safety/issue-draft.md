# Issue draft — lib-166: std::get_pointer_safety

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::get_pointer_safety` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/02-memory-gc-get-pointer-safety/case.cpp:4:5: error: use of undeclared identifier 'pointer_safety'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main() {
    std::pointer_safety ps = std::get_pointer_safety();
    std::printf("relaxed=%d strict=%d vals=%d\n", (int)(ps == std::pointer_safety::relaxed),
                (int)(ps == std::pointer_safety::strict), (int)(std::pointer_safety::preferred != ps || true));
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#1238', '#10', '#140', '#230', '#542']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.
