# C++20: `std::is_convertible_v<T&, T>` is true when the copy constructor is `explicit` (makes `copy_constructible` / `copyable` wrongly true)

**Status**: NEW issue candidate. Related-but-distinct open issue: #656 ("Passing a class by value ignores a converting constructor when the copy constructor is explicit" — an overload-resolution bug, not a type-trait/concept one).
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp` in this directory)

```cpp
#include <concepts>
#include <cstdio>
struct E { E() = default; explicit E(const E&) = default; E(E&&) = default; };
int main() {
  printf("is_convertible=%d copy_constructible=%d\n",
         (int)std::is_convertible_v<E&, E>, (int)std::copy_constructible<E>);
}
```

| compiler | cc | output |
|---|---|---|
| gcc 16.2.0 | 0 | `is_convertible=0 copy_constructible=0` |
| clang 23.1.7 (GCC16 libstdc++) | 0 | `is_convertible=0 copy_constructible=0` |
| **ftlc 0.5.5** | 0 | **`is_convertible=1 copy_constructible=1`** |

In case.cpp the `ex` lane is `ftlc ex=1111` vs `gcc/clang ex=0000` (`std::copy_constructible<ExpCopy>`, `std::is_convertible_v<ExpCopy&,ExpCopy>`, `std::convertible_to<ExpCopy&,ExpCopy>`, `std::copyable<ExpCopy>`).

Small variations (measured, not in repro): without the `E(E&&)` line ftlc is correct (0); adding a `E(const char*)` converting ctor flips it back to 1 — i.e. it depends on which ctor is picked by copy-initialization. `std::is_convertible_v<E&, E>` alone (no `<concepts>` needed) shows the bug: `#include <type_traits>` is enough.

## Standard basis

- ISO C++20 [meta.rel] (`is_convertible<From, To>`): true iff the invented function `To test() { return declval<From>(); }` is well-formed — i.e. **copy-initialization**. An `explicit` copy constructor is not a candidate for copy-initialization → `is_convertible_v<E&, E> == false` (GCC/Clang agree).
- ISO C++20 [concept.convertible]: `convertible_to<From,To> = is_convertible_v<From,To> && requires { static_cast<To>(declval<From>()); }`.
- ISO C++20 [concept.copyconstructible]: `copy_constructible<T> = move_constructible<T> && constructible_from<T,T&> && convertible_to<T&,T> && ...` → false.
- ISO C++20 [concept.copyable] builds on `copy_constructible` → false.

## Got vs expected

```
expected: is_convertible=0 copy_constructible=0
got:      is_convertible=1 copy_constructible=1
```

## Root cause (ftlc source)

`Parser::probe_convertible` (src/front/sema_templates.cpp:10527) calls `probe_copy_init(to, declval_expr(from))`; `probe_copy_init` (src/front/sema_templates.cpp:10404-10421) takes the `to->is_class() && to->kind != TypeKind::Ref` branch and calls `init_object(new_temp(to), e, ...)`, which does not enforce the copy-initialization restriction (explicit copy ctor must not be used) — direct-init semantics are used. Also note `declval_expr` passes `ref_cv(a)` (an xvalue? — it builds `Types::ref(...)` with `rref = false` for `E&` vs `E&&`), so the `T&` vs `T&&` distinction hinges on `ref_cv`/`rref`.

## Proposed fix

In `probe_copy_init` (non-`direct` callers, i.e. copy-init context), reject an explicit copy/move constructor selected for a class target, the same way the copy-initialization path of `check_init` already does for variables.
