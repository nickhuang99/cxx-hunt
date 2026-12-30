# issue-draft — std::tuple_element out-of-range index on std::array accepted (no diagnostic; yields element type)

## status
NEW candidate. Dedup (dedup-search.txt): no match; #1306 is the C++14 `tuple_element_t` alias on non-tuple types (different: that one is the alias; this one is the primary `::type` on an in-range container with out-of-range index).

## Version
ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; flags `-std=c++11 -O0`

## Minimal repro (07-tuple-element/min_repro.cpp)
```cpp
#include <array>
#include <tuple>
#include <type_traits>
int main() {
    typedef std::tuple_element<3, std::array<int,2>>::type T;   // out of range
    return std::is_same<T, int>::value ? 0 : 1;
}
```
(ftlc compiles cc=0, runs rc=0 → `T` is deduced as `int`, i.e. out-of-range index silently aliases element type.)

| compiler | -std=c++11 cc | diagnostic |
|---|---|---|
| gcc 16.2.0 | 1 | `static assertion failed: array index is in range` (libstdc++ array:502) |
| clang 23.1.7 | 1 | same static_assert |
| **ftlc 0.5.5** | **0** | none; runs rc=0 |

## Standard basis
- ISO C++11 [tuple.helper] `template<size_t I, class T> struct tuple_element;` and [array.tuple] `template<size_t I, class T, size_t N> struct tuple_element<I, array<T,N>>` — the specialization is valid only for I < N (cppreference container/array/tuple_element: "I must be in range 0..N-1").
- Note the sibling: out-of-range index on `std::pair` (`tuple_element<2, pair<int,int>>`) IS rejected by ftlc (cc=1) — so the gap is specific to the array specialization.
