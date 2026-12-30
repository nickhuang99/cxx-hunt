# [draft for HP review] std::is_aggregate is false for a class whose default constructor is `= default` on first declaration

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed89a7cdd3d308a9ba25953f9fbec10 (checked master 2026-12-30)
Standard: -std=c++17 -O0 (same result under -std=c++20 / -std=c++23)

## Reproducer (min_is_aggregate_defaulted_ctor.cpp)

```cpp
#include <type_traits>
struct D { int x; D() = default; };
static_assert(std::is_aggregate<D>::value, "defaulted-on-first-declaration ctor is not user-provided -> aggregate in C++17");
int main(){ return std::is_aggregate<D>::value ? 0 : 1; }
```

## Actual

```
$ FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++17 -O0 min_is_aggregate_defaulted_ctor.cpp -o out
min_is_aggregate_defaulted_ctor.cpp:3:15: error: static assertion failed: defaulted-on-first-declaration ctor is not user-provided -> aggregate in C++17
1 error   (exit 1)
```

## Expected

gcc 16.2.0: cc=0, program returns 0 (is_aggregate<D> == true)
clang 23.1.7 (-isystem /usr/include/c++/11 ...): cc=0, returns 0; also cc=0 with gcc 16 headers.

## Scope (broader probe, probe_edge.cpp)

ftlc prints `agg=1 nod=0 empty=1 arr=1` for the basic trait values but reports false for:
`struct D { int x; D() = default; }` and `struct H { int x; ~H() = default; }` — both static_asserts fail (probe_edge.cpp L17 first reported).
Runtime table (all three compile, `-std=c++17 -O0`):
gcc & clang: A=1 B=1 C=0 D=1 E=1 F=1 G=1 H=0   (B=D()=default, E=(const E&)=default, F()=delete, G default ctor+dtor)
ftlc:        A=1 B=0 C=0 D=0 E=0 F=0 G=0 H=0   (any explicitly-defaulted/deleted ctor or defaulted dtor clears aggregate)

## Standard / root cause

ISO C++17 [dcl.init.aggr]/1: an aggregate is a class with no user-provided, explicit, or inherited constructors, no private/protected non-static data members, no virtual functions, no virtual/private/protected base classes. A function is user-provided if it is user-declared and not explicitly defaulted/deleted on its first declaration ([dcl.fct.def.default]/5). So `D() = default` on first declaration is NOT user-provided → D is still an aggregate. gcc/clang agree (1).
ftlc: src/front/sema_templates.cpp:10858 `r = aggregate_class(t->sd) && !is_init_list(t);` and Parser::aggregate_class (10875) rejects every `sd->methods` entry with `is_ctor` (`r &= !m->is_ctor;`) and sets false for `sd->dtor` defaulted only in is_implicit_lifetime, so explicit `= default` ctors/dtors are treated as user-provided.

## Dedup

See dedup-search.txt — GitHub issue search repo:rysana-os/ftlc queries `is_aggregate defaulted`, `is_aggregate user-provided constructor`, `type_traits is_aggregate`, `aggregate defaulted constructor` all total_count=0; `is_aggregate` total=3 unrelated (#1120/#205/#169). Not a duplicate.

## Impact

`std::is_aggregate` is reported as defined (__cpp_lib_is_aggregate=201703L) but returns wrong results for common classes with `= default` special members, breaking template SFINAE/aggregate-initialization dispatch.
