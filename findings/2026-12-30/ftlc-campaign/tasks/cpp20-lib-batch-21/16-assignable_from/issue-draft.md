# C++20: `std::assignable_from<LHS, RHS>` is true when `std::is_assignable_v<LHS, RHS>` is false and the equivalent `requires` is unsatisfied

**Status**: NEW issue candidate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp` in this directory)

```cpp
#include <concepts>
#include <cstdio>
struct VA { VA& operator=(const volatile VA&) { return *this; } };
int main() {
  printf("is_assignable=%d assignable_from=%d\n",
         (int)std::is_assignable_v<VA&, VA>, (int)std::assignable_from<VA&, VA>);
}
```

| compiler | cc | output |
|---|---|---|
| gcc 16.2.0 | 0 | `is_assignable=0 assignable_from=0` |
| clang 23.1.7 (GCC16 libstdc++) | 0 | `is_assignable=0 assignable_from=0` |
| **ftlc 0.5.5** | 0 | **`is_assignable=0 assignable_from=1`** |

Also measured: writing out the concept body by hand in ftlc gives 0 (`std::is_lvalue_reference_v<VA&> && std::common_reference_with<const VA&, const VA&> && requires(VA& l, VA&& r){ { l = static_cast<VA&&>(r) } -> std::same_as<VA&>; }` → 0), so ftlc's std::assignable_from disagrees with the concept definition it ships in `src/rt/prelude/type_traits.hpp:589-591` (and with its own `std::is_assignable_v`).

`VA` has only `VA& operator=(const volatile VA&)`: assigning an rvalue `VA` cannot bind to `const volatile VA&`, so `VA& = VA&&` is invalid.

## Standard basis

- ISO C++20 [concept.assignable]:
  `assignable_from<LHS,RHS> = is_lvalue_reference_v<LHS> && common_reference_with<const remove_reference_t<LHS>&, const remove_reference_t<RHS>&> && requires(LHS lhs, RHS&& rhs) { { lhs = std::forward<RHS>(rhs) } -> same_as<LHS>; }`
  For `VA&` / `VA`: first true, `common_reference_with<const VA&, const VA&>` true, the `requires` is false → concept false.
- libstdc++ `concepts:147-153` is the same formula; GCC/Clang both give 0.

## Got vs expected

```
expected: is_assignable=0 assignable_from=0
got:      is_assignable=0 assignable_from=1
```

## Root cause (ftlc source, pointer)

Concept evaluation for the library concept `assignable_from` goes through the closure/shape fast path: `ShapeRule::AssignFrom` in `src/front/sema_templates.cpp:7737-7741` accepts `t->kind == Ref && !rref && !cv_through(t)` and `scalar(l) && unqual(unref(r)) == l && !(cv_through(r) & vol)`; for class types it returns -1, but somewhere in the fallback the requires-clause is not re-evaluated faithfully — the net effect is `assignable_from<VA&,VA> == 1` while the identical hand-written requires is 0. (The shape rule's scalar branch also never looks at the actual operator=, so it would accept a `scalar` type with a deleted assignment operator — worth checking.)

## Proposed fix

Make the fallback of `ShapeRule::AssignFrom` (non-scalar case) evaluate the same `requires` expression as the library definition, or simply always instantiate the concept body; assert in a test that `assignable_from<VA&,VA> == 0`.
