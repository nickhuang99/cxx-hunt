# Issue draft — lib-165: std::allocator

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::allocator` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-165/12-memory-allocator/case.cpp:6:7: error: no member function named 'construct' in 'std::allocator<int>'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main() {
    std::allocator<int> a;
    int* p = a.allocate(2);
    a.construct(&p[0], 7);
    std::printf("v=%d same=%d\n", p[0], (int)(std::allocator<int>::rebind<double>::other().max_size() > 0));
    a.destroy(&p[0]);
    a.deallocate(p, 2);
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#140', '#649', '#1091', '#1163']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.
