# Issue draft — lib-166: std::uninitialized_copy_n

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::uninitialized_copy_n` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=1
- clang cc=1
- ftlc cc=0
- note: gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/14-memory-uninitialized-copy-n/case.cpp:9:39: error: expected identifier before 'int' | clang: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/14-memory-uninitialized-copy-n/case.cpp:9:39: error: expected a class name after '~' to name a destructor

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main() {
    int src[3] = {4, 5, 6};
    void* raw = operator new(sizeof(int) * 3);
    int* p = (int*)raw;
    std::uninitialized_copy_n(src, 3, p);
    std::printf("v=%d %d %d\n", p[0], p[1], p[2]);
    for (int i = 0; i < 3; ++i) p[i].~int();
    operator delete(raw);
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#302', '#454', '#951', '#963']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.
