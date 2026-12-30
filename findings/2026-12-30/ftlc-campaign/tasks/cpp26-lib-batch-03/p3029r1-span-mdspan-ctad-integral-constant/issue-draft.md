# Issue draft — P3029R1: ftlc's `std::span` CTAD does not treat `std::integral_constant` as a static extent (mdspan half = known #810)

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — mdspan half already OPEN #810; **std::span half is NOT in #810 → new issue**.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 (gcc16 headers) accept.
**类别**: std library / <span> CTAD deduction guide (P3029R1).

## Minimal repro (min.cpp)
```cpp
#include <span>
#include <type_traits>
#include <cstddef>
int main() {
  int a[5]{};
  std::span s{std::begin(a), std::integral_constant<std::size_t, 3>{}};
  static_assert(std::is_same_v<decltype(s), std::span<int, 3>>);
  return (int)s.size();
}
```

## Expected (gcc 16.2.0, clang 23.1.7 with gcc16 headers)
cc=0; runs, rc=3. `std::span{begin, integral_constant<size_t,N>}` deduces `std::span<int, N>` (P3029R1: `span(It, End)` guide uses `maybe-static-ext`).

## Got (ftlc 0.5.5)
```
min.cpp:7:17: error: static assertion failed
  7 |   static_assert(std::is_same_v<decltype(s), std::span<int, 3>>);
```
The deduced type is `std::span<int, 18446744073709551615>` (dynamic_extent) — see the clang 23.1.7-libstdc++-11 diagnostic in result.txt ("std::span<int, 18446744073709551615>"). The mdspan half (`std::mdspan md(a, integral_constant<int,3>{}, integral_constant<int,4>{})` does not deduce `std::extents<size_t,3,4>`, rank_dynamic=2) is **already reported in OPEN #810** (same repro, `mdspan_flat.hpp:292,482-483`); this issue is about the `std::span` deduction guides only — add both to #810 or file separately, HP decides.

## Standard
P3029R1 "New CTAD for std::span and std::mdspan with integral constants" (C++26); [span.cons] deduction guide / [mdspan.extents.cons]; cppreference `cpp/container/span/deduction_guide.html`.
