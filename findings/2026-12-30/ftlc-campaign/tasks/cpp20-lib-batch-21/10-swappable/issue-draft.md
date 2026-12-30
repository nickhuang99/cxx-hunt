# C++20: `std::swappable<T>` is true for a type whose destructor is potentially throwing (should be false)

**Status**: NEW issue candidate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp` in this directory)

```cpp
#include <concepts>
#include <cstdio>
struct TD { ~TD() noexcept(false) {} };   // dtor not noexcept -> destructible<TD> == false
int main() { printf("swappable=%d\n", (int)std::swappable<TD>); }
```

| compiler | cc | output |
|---|---|---|
| gcc 16.2.0 | 0 | `swappable=0` |
| clang 23.1.7 (GCC16 libstdc++) | 0 | `swappable=0` |
| **ftlc 0.5.5** | 0 | **`swappable=1`** |

In this batch's case.cpp the same divergence shows up on `swappable_with<TD&, TD&>` and `swappable<TD[2]>` (ftlc `td=111`, gcc/clang `td=000`).

## Standard basis

- ISO C++20 [concept.destructible]: `destructible<T> = is_nothrow_destructible_v<T>` → false for `TD`.
- ISO C++20 [concept.moveconstructible]: `move_constructible<T> = constructible_from<T, T> && convertible_to<T, T>`, and `constructible_from` requires `destructible<T>` → false for `TD`.
- ISO C++20 [concept.swappable] p2.3: the built-in exchange branch of `ranges::swap(E1,E2)` applies only when E1/E2 are lvalues of type T that models `move_constructible<T>` and `assignable_from<T&, T>`; for `TD` that branch is not viable, there is no ADL swap (the deleted `swap(T&,T&)` in the CPO's overload set is the only candidate) → `swappable<TD>` is false. Likewise `swappable<TD[2]>` and `swappable_with<TD&,TD&>`.

## Got vs expected

```
expected: swappable=0
got:      swappable=1
```

## Root cause (ftlc source)

`src/rt/prelude/type_traits.hpp:594-597`:

```cpp
template <class T> inline constexpr bool __ftl_swappable_v = requires(T& a, T& b) { __ftl_own_swap(a, b); }
    || (is_move_constructible_v<T> && is_move_assignable_v<T>) || __ftl_pair_swap<T>;
template <class T> concept swappable = __ftl_swappable_v<remove_reference_t<T>>;
```

The fallback branch tests `is_move_constructible_v<T> && is_move_assignable_v<T>` (language traits), not the library concepts `move_constructible<T> && assignable_from<T&, T>`; it therefore misses the `destructible<T>` (nothrow) requirement.

## Proposed fix

Replace the fallback with a `requires` expression over `swap` semantics, or at minimum require `destructible<T>` / `is_nothrow_destructible_v<T>`:
`(is_move_constructible_v<T> && is_move_assignable_v<T> && is_nothrow_destructible_v<T>)`.
