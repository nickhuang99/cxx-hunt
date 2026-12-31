# Issue draft — lib-109: std::is_virtual_base_of

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::is_virtual_base_of` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/10-types-is-virtual-base-of/case.cpp:4:41: error: use of undeclared identifier 'is_virtual_base_of_v'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <type_traits>
#include <cstdio>
struct V{}; struct A : virtual V{}; struct B : A{};
int main(){ std::printf("%d %d\n", (int)std::is_virtual_base_of_v<V,B>, (int)std::is_virtual_base_of_v<A,B>); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#41', '#43', '#44', '#104']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1353 — reference it, do not re-file.
