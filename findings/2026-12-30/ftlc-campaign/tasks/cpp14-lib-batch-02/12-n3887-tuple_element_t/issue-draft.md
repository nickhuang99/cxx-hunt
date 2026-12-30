# issue-draft — std::tuple_element_t yields a type for non-tuple-likes (std::string, int, void, int[N])

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++14 -O0` (also cc=0 at `-std=c++17/20/23`) with FTLC_NOCACHE=1
**Feature**: N3887 std::tuple_element_t

## Summary
`std::tuple_element<I, T>` is only specialized for tuple-like types (`std::tuple`, `std::pair`, `std::array`, …). The primary template has no `type` member, so `std::tuple_element_t<I, T>` for any other type (e.g. `std::string`, `int`, `void`, `int[3]`, `std::vector<int>`) must be ill-formed. gcc 16.2.0 and clang 23.1.7 reject it (incomplete/undefined `tuple_element`). ftlc accepts `tuple_element_t<0, std::string>` and produces a type of size 1 (neither `char`, `std::string`, `void` nor `nullptr_t`).

Oddly, the non-alias form `std::tuple_element<0, std::string>::type` **is** correctly rejected by ftlc (cc=1, "no type named 'type' in 'std::tuple_element<0, std::string>'") — the defect is on the alias `tuple_element_t` path only.

Source: `src/rt/prelude/type_traits.hpp:322-333` (primary `struct tuple_element {};` plus constrained partial specializations, then `tuple_element_t = typename tuple_element<I,T>::type`).

## Minimal repro (`min/min_tuple_element_string.cpp`)
```cpp
#include <tuple>
#include <string>
#include <cstdio>
int main() {
    using S = std::tuple_element_t<0, std::string>;
    std::printf("%zu\n", sizeof(S));
    return 0;
}
```
| compiler | cc | output |
|---|---|---|
| gcc 16.2.0 | 1 | `error: invalid use of incomplete type 'struct std::tuple_element<0, std::__cxx11::basic_string<char> >'` |
| clang 23.1.7 | 1 | `error: implicit instantiation of undefined template 'std::tuple_element<0, std::basic_string<char>>'` |
| **ftlc 0.5.5** | **0** | **`1`** |

Other non-tuple types accepted by ftlc (`min/min_tuple_element_int.cpp`, `min/min_tuple_element_array.cpp`):
- `tuple_element_t<0, int>`, `<1,int>`, `<3,int>` → cc=0, sizeof 1
- `tuple_element_t<0, void>` → cc=0, sizeof 1
- `tuple_element_t<0, int[3]>` / `<0, int[4]>` → cc=0, sizeof 1
- `tuple_element_t<0, std::vector<int>>` → cc=0, sizeof 1

Valid uses agree three-way: `tuple_element_t` on `tuple`, `pair`, `array`, `const tuple` all match (`case.cpp`, `y1`, `y2`).

## Standard reference
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/tuple_element.html`: only `tuple_element<I, tuple<Types...>>` (and the pair/array specializations on their own pages) exist; the primary template has no member `type`.
- [tuple.helper] / N3887.

## Environment
- ftlc 0.5.5 (x64-linux) HEAD 04df8fc49ed8; gcc 16.2.0; clang 23.1.7 (libstdc++-11 headers + `-lm`).
- `-std=c++14 -O0`; FTLC_NOCACHE=1.

## Dedup
GitHub issue search (repo:rysana-os/ftlc), 2026-12-30: `"tuple_element_t string"` 0, `"tuple_element"` 1 hit (#1036 dependent decltype variable template — unrelated), `"tuples_by_type"` 0. No existing issue. See `dedup-search.txt`.
