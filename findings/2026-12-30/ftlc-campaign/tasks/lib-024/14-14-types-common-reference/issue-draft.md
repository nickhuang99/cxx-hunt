# issue-draft (family of closed #731) — common_reference_t<A,B> yields a placeholder type instead of a hard error

Status: **family member of #731** (`std::common_type_t<void, int>` compiles to a placeholder type instead of a substitution failure, closed 2026-12-28) — HP 复核后决定是否补评论/重开。

## Observed on ftlc 0.5.5 (04df8fc49ed8, x64-linux), -std=c++20 -O0

```cpp
#include <type_traits>
#include <cstdio>
struct A { int a; };
struct B { int b; };
int main() {
  using R = std::common_reference_t<A, B>;
  printf("sizeof=%zu\n", sizeof(R));
}
```

- gcc 16.2.0: error `no type named 'type' in 'struct std::common_reference<A, B>'`
- clang 23.1.7 (libstdc++16 头): error `no type named 'type' in 'std::common_reference<A, B>'`
- ftlc 0.5.5: compiles, runs → `sizeof=1`

Root: `src/rt/prelude/type_traits.hpp:822` `using common_reference_t = typename common_reference<T...>::type;` — when `common_reference<A,B>` has no `type`, the front end invents a placeholder type instead of rejecting (same as #731's `common_type` case; ftlc's `common_reference<A,B>` DOES inherit from `__ftl_cref1` with no `type`, so the alias must fail).

## Repro
`repro_min.cpp` in this directory; cmd in `cmd.txt`.

## Also verified (not a bug)
- `std::common_type_t<void,int>` STILL reproduces #731 on current ftlc 0.5.5 despite issue state=closed (0 0 0 0 / 0 0 / 1 1).
