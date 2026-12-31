# Issue draft — lib-167: LiteralType

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `LiteralType` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-167/17-named-req-literaltype/case.cpp:7:48: error: use of undeclared identifier 'is_literal_type'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <type_traits>
#include <cstdio>
struct L { int v; constexpr L(int x) : v(x) {} };
constexpr L g(5);
static_assert(g.v == 5, "constexpr");
int main() {
    std::printf("v=%d literal=%d\n", g.v, (int)std::is_literal_type<L>::value);
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#279', '#18', '#20', '#22']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.
