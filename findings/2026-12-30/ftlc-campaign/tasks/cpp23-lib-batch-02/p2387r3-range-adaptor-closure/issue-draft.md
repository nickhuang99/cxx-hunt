# issue-draft · P2387R3 — noexcept(std::plus<int>{}(1,2)) is true in ftlc (std::prelude functors have no noexcept)

**Title**: ftlc reports `noexcept(std::plus<int>{}(1,2)) == true` (and less/equal_to/minus) — prelude functors + noexcept() inaccuracy
**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: wrong compile-time constant (`noexcept` operator), can flip `if constexpr`/constraints

## Minimal repro
```cpp
#include <functional>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)noexcept(std::plus<int>{}(1,2)), (int)noexcept(std::plus<void>{}(1,2))); }
```
(`repro_noexcept_plus.cpp`, `repro_noexcept_shows_plus_int.cpp`, `repro_noexcept_plain_struct.cpp`)

## Observed
| compiler | output |
|---|---|
| gcc 16.2.0 | `0 1` |
| clang 23.1.7 | `0 1` |
| ftlc 0.5.5 | `1 1` |

Probe of several prelude functors in ftlc: `less=1 equal=1 plus=1 minus=1 plusv=1` vs gcc/clang `0 0 0 0 1`.
A **user** template functor with the identical shape (`template<class T> struct myplus { T operator()(const T&,const T&) const {...} }`)
gives `0` on ftlc too — so the bug is specific to ftlc's embedded prelude functors, not template substitution in general.

## Expected
[expr.unary.noexcept]: `noexcept(expr)` is true only if the expression is non-throwing; a function without a `noexcept`
specifier is potentially-throwing. `std::plus<int>::operator()` in [plus]: `constexpr T operator()(const T&, const T&) const;`
— no noexcept specifier; libstdc++/libc++ both yield `noexcept == false` for the primary template (only the transparent
`plus<void>` has the conditional noexcept). So `noexcept(std::plus<int>{}(1,2))` must be **false**.

## Root cause candidate
`src/rt/prelude/utility.hpp:210` (embedded copy `build/gen/runtime_embed.cpp:27694`):
```cpp
template <class T = void> struct plus {
  T operator()(const T& a, const T& b) const { return a + b; }
};
```
(no noexcept) — yet ftlc's `noexcept()` evaluation for these prelude specializations yields true (whereas a user template
functor yields false). Also hits `std::bind_back(std::plus<int>{},10)` and any `noexcept(...)` used in a constraint.
