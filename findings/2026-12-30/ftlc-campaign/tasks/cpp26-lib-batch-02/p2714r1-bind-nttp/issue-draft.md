# issue-draft · p2714r1-bind-nttp — ftlc rejects bind_front<&fn>(...) / bind_back<&fn>(...) / not_fn<&fn>() (NTTP callables)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: rejects-valid (P2714R1)

## Minimal repro (`min/min.cpp`)
```cpp
#include <functional>
int add(int a, int b){ return a+b; }
int main(){ auto f = std::bind_front<&add>(10); return f(5)==15 ? 0 : 1; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min/min.cpp -o out`

## Observed
| compiler | compile rc | first error |
|---|---|---|
| gcc 16.2.0 | 0 | — |
| clang 23.1.7 | 0 | — |
| ftlc 0.5.5 | 1 | `error: expected a type` (at `std::bind_front<&add>`) |

`std::bind_back<&add>(10)` and `std::not_fn<&pos>()` fail the same way (`expected a type`).
`case.cpp` gcc/clang output `15 15 1 0`.

## Expected (standard basis)
ISO C++26 [func.bind_front] / [func.bind_back] / [func.not_fn] overloads (2)(4) and (2):
`template <auto ConstFn, class... Args> constexpr ... bind_front(Args&&...)`, where `ConstFn` is a constant
callable expression (function pointer / pointer-to-member / structural class).
cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/bind_front.html`

## Dedup
GitHub search `repo:rysana-os/ftlc P2714` → 0; `bind_front` → 1 (#701 FTM only); `not_fn` → #1104 (different: invocability of invalid forward). No known issue for the NTTP overloads.
