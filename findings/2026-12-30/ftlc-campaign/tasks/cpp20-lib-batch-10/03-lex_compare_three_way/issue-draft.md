# issue-draft — std::lexicographical_compare_three_way accepts a comparator returning bool (missing Mandates check)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Related**: #657 (closed, unrelated weak_ordering overload ambiguity)

## Summary

ISO C++20 [alg.three.way]/2 Mandates: `decltype(comp(*b1, *b2))` is a comparison category type
(`strong_ordering` / `weak_ordering` / `partial_ordering`). Passing a bool-returning lambda makes the program
ill-formed. libstdc++ enforces it with a `static_assert` (`stl_algobase.h:1881`); gcc 16.2.0 and clang 23.1.7
reject. ftlc 0.5.5 accepts the program (cc=0) and runs it, because `algorithm.hpp:760` only computes
`using R = decltype(comp(*b1, *b2));` and never asserts the comparison-category requirement.

```cpp
// repro_min.cpp
#include <algorithm>
#include <vector>
int main() {
  std::vector<int> a{1}, b{2};
  auto r = std::lexicographical_compare_three_way(a.begin(), a.end(), b.begin(), b.end(),
                                                  [](int x, int y) { return x < y; });
  return r < 0;
}
```

## Actual vs expected

| compiler | cc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `static assertion failed` (stl_algobase.h:1881), `cannot convert 'const std::strong_ordering' to 'bool'` |
| clang 23.1.7 (GCC16 headers) | 1 | `static assertion failed` |
| **ftlc 0.5.5** | **0** | accepted, binary exits 0 |

## Standard reference
- ISO C++20 [alg.three.way]/2 Mandates: `decltype(comp(*b1, *b2))` is a comparison category type.
- cppreference `cpp/algorithm/lexicographical_compare_three_way` ("The return type must be a comparison category type.")

## Dedup
`dedup-search.txt`: GitHub search `repo:rysana-os/ftlc lexicographical_compare_three_way` → total 0; local 1274-issue
snapshot 0 hits. New issue candidate (HP to verify).
