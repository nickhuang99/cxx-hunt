# Issue draft — std::to_array lvalue overload accepts a move-only element (Mandates [array.creation]/1 not enforced)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Standard**: C++20 [array.creation]/1 (P0325R4): `template<class T, size_t N> constexpr array<remove_cv_t<T>,N> to_array(T (&a)[N]);` — *Mandates*: `is_array_v<T>` is false and `is_constructible_v<remove_cv_t<T>, T&>` is true.
cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/array/to_array.html` ("This overload is ill-formed when std::is_constructible_v<T, T&> is false").

## Minimal repro (`repro_min.cpp`)
```cpp
#include <array>
#include <memory>
int main() {
  std::unique_ptr<int> p[1];
  p[0] = std::make_unique<int>(5);
  auto a = std::to_array(p);   // lvalue overload (1): unique_ptr is copyable-constructible from T&? NO
  (void)a;
  return 0;
}
```

## Actual vs expected (three-way, -std=c++20 -O0)
| compiler | compile rc | run rc | first line |
|---|---|---|---|
| gcc 16.2.0 | 1 | not_run | `/…/array:435:21: error: static assertion failed` (is_constructible_v<unique_ptr<int>, unique_ptr<int>&>) |
| clang 23.1.7 (gcc16 headers) | 1 | not_run | `/…/array:435:21: error: static assertion failed due to requirement 'is_constructible_v<…>'` |
| **ftlc 0.5.5** | **0** | 134 (double free abort) | ftlc has no diagnostic; the accepted program constructs two unique_ptr owners of the same int and aborts at runtime (`free(): double free detected`) |

## Root cause (ftlc source)
`src/rt/prelude/array_optional.hpp:636-638`:
```cpp
template <class T, unsigned long N> constexpr array<remove_cv_t<T>, N> to_array(T (&a)[N]) {
  return __ftl_to_array(a, make_index_sequence<N>{});
}
```
The lvalue overload has no `static_assert(is_constructible_v<remove_cv_t<T>, T&>)` (nor `!is_array_v<T>`) Mandates check, so it forwards into `__ftl_to_array` which does `return {{a[I]...}}` — with `unique_ptr` this copy-initializes elements from lvalues, accepted by ftlc (ftlc accepts the offending copy-construct that libstdc++ would reject), producing an owning double-free at runtime.

## Secondary probe (same root cause)
`int a[2][3]; std::to_array(a)` — multidimensional built-in array: gcc/clang reject (Mandates `!is_array_v<T>`); ftlc accepts (rc=0). See also `n01neg.cpp`.

## Dedup
See `dedup-search.txt` (4 queries, all 0 hits).
