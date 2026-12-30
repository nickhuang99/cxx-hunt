# Issue draft — ftlc accepts ill-formed non-dependent requires-expression ([expr.prim.req]/4)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

A requires-expression that is NOT within a templated entity and whose requirements contain an invalid type
must make the program ill-formed ([expr.prim.req]/4: "If a requires expression contains invalid types or
expressions in its requirements, and it does not appear within the declaration of a templated entity, then
the program is ill-formed"). ftlc accepts such a program and evaluates the expression to `false`
(same as the template-substitution case), while gcc 16.2.0 and clang 23.1.7 reject it.

This is library-adjacent: the usual way to test cppreference's "iterator_traits is SFINAE-friendly"
(iterator_traits.html, C++20) is `requires { typename std::iterator_traits<T>::value_type; }` at namespace
scope or in a non-template function; gcc/clang reject the non-template spelling, ftlc silently accepts.

Discovered during the FTLC C++20 memory+iterator batch (cpp20-lib-batch-20), feature
`15-iterator_traits` (probe `probe_requires_nondep.cpp`).

## Minimal repro (`min_requires_nondep.cpp`)

```cpp
struct X {};
constexpr bool b = requires { typename X::nope; };
int main(){ return b; }
```

Variant 2 (`min_requires_nondep_sizeof.cpp`): same inside a non-template function body.

## Actual vs expected

| compiler | cc | output | expected |
|---|---|---|---|
| gcc 16.2.0 | 1 | `error: 'nope' in 'struct X' does not name a type` | reject |
| clang 23.1.7 | 1 | `error: no type named 'nope' in 'X'` | reject |
| **ftlc 0.5.5** | **0** | **run rc=0 (b == false)** | must be ill-formed |

Also reproduced with `std::iterator_traits<NotIter>::value_type` (probe_requires_nondep.cpp):
gcc/clang cc=1, ftlc cc=0 run rc=0.

## Standard reference

- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/requires.html`:
  "If a requires expression contains invalid types or expressions in its requirements, and it does not appear
  within the declaration of a templated entity, then the program is ill-formed."
- ISO C++20 [expr.prim.req]/4.

## Non-issues / boundaries checked

- Inside a template/concept (`template<class T> concept C = requires { typename T::nope; };`) all three
  compilers agree: cc=0, C<X> == 0. Only the NON-dependent spelling diverges.
- `iterator_traits` SFINAE-friendliness itself (`std::iterator_traits<NotIter>` empty, default-constructible)
  agrees across all three — see `case.cpp`, `probe_result.txt`.

## Dedup

See `dedup-search.txt`. Nearest existing issues: #1280 (requires-clause on non-templated function, different
rule), #421 (lazy template parsing accepts invalid code, design note). No issue matches this construct.
