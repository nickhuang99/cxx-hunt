# Issue draft — lib-165: std::auto_ptr

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::auto_ptr` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-165/16-memory-auto-ptr/case.cpp:4:5: error: use of undeclared identifier 'auto_ptr'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main() {
    std::auto_ptr<int> p(new int(5));
    std::auto_ptr<int> q(p);
    std::printf("q=%d p_null=%d\n", *q, (int)(p.get() == 0));
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#81', '#110', '#140', '#141']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.
