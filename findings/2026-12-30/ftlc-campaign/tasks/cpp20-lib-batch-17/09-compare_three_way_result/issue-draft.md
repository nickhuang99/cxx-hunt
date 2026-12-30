# C++20: `std::compare_three_way_result_t<T>` yields a type for non-spaceship types (alias template skips the missing `::type`)

**Status**: NEW issue candidate; same alias-SFINAE family as open **#1306** (`std::tuple_element_t` yields a type for non-tuple-like types). The non-alias form `std::compare_three_way_result<NoSuch>::type` IS rejected by ftlc (that is why `case.cpp` negative probe at `neg_no_spaceship.cpp` uses the `_t` alias).

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp`)

```cpp
#include <compare>
#include <cstdio>
struct NoSuch {};
int main() {
  using T = std::compare_three_way_result_t<NoSuch>;
  std::printf("%zu\n", sizeof(T));
  return 0;
}
```

| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 | `compare:548:11: error: no type named 'type' in 'struct std::__detail::__cmp3way_res_impl<NoSuch, NoSuch>'` |
| clang 23.1.7 | 1 | `compare:548:5: error: no type named 'type' in 'struct std::__detail::__cmp3way_res_impl<NoSuch, NoSuch>'` |
| **ftlc 0.5.5** | **0** | `1` (sizeof(T) == 1; T is an unspecified non-strong/weak/partial type) |

## Standard basis

- ISO C++20 [cmp.categories] / [utility] `compare_three_way_result`: `template<class T, class U = T> struct compare_three_way_result;` — has `type` only when `decltype(declval<const T&>() <=> declval<const U&>())` is valid; otherwise the primary template has no `type`, so `compare_three_way_result_t<T>` is ill-formed for a type with no `<=>`.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/compare_three_way_result.html` ("Member types: type — the result type of operator<=> on const-qualified lvalue of T and U"; possible implementation shows a primary template with no `type`).

## Observed ftlc source (/tmp/rysana-os-ftlc-04df8fc, read-only)

- `src/rt/prelude/utility.hpp:151-156`:
  `template <class T, class U, class = void> struct __ftl_cmp3_res {};`
  `template <class T, class U> struct __ftl_cmp3_res<T, U, void_t<decltype(... <=> ...)>> { using type = decltype(... <=> ...); };`
  `template <class T, class U = T> struct compare_three_way_result : __ftl_cmp3_res<T, U> {};`
  `template <class T, class U = T> using compare_three_way_result_t = typename compare_three_way_result<T, U>::type;`
  The direct `::type` access is rejected (`no type named 'type' in 'std::compare_three_way_result<NoSuch, NoSuch>'`), but the alias `compare_three_way_result_t` is accepted in a context where the resulting type is only used as `sizeof`/a complete-type-less use — ftlc's alias substitution falls back to some placeholder type (sizeof == 1, trivial, not equal to strong/weak/partial/int/bool). Same class of defect as #1306.

## Dedup

See `dedup-search.txt`: `compare_three_way_result` → 0; `compare_three_way_result_t` → 0; same-family #1306 found via `alias template no type`.
