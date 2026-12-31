# Issue draft — lib-165: std::allocation_result (C++23)

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::allocation_result (C++23)` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=1
- clang cc=1
- ftlc cc=0
- note: gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-165/11-memory-allocation-result/case.cpp:4:10: error: 'allocation_result' is not a member of 'std' | clang: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-165/11-memory-allocation-result/case.cpp:4:10: error: no member named 'allocation_result' in namespace 'std'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main() {
    std::allocation_result<int*> a;
    a.ptr = 0; a.count = 3;
    std::printf("count=%zu\n", (size_t)a.count);
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#230', '#140', '#141', '#222']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.
