# Issue draft (candidate bug — HP must reproduce before filing)

**Title**: `C++23: view_interface<D>::cbegin() / cend() members are missing (ftlc's __ftl_view_iface has no cbegin/cend)`

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0`

## Summary
C++23 [range.view.interface] (P2325R3 wording) adds `constexpr auto cbegin();` and `constexpr auto cend();` to
`std::ranges::view_interface<D>` (default implementation: `ranges::cbegin(static_cast<D&>(*this))` /
`ranges::cbegin(static_cast<const D&>(*this))` for the const overload). ftlc's `__ftl_view_iface<D>`
(`src/rt/prelude/ranges.hpp:2062-2094`) provides empty/front/size/data/back/operator[] but NO cbegin/cend, so any view
derived from `view_interface<D>` that does not write its own cbegin/cend fails to compile.

## Minimal repro (repro_min.cpp)
```cpp
#include <ranges>
#include <vector>
struct V : std::ranges::view_interface<V> {
  std::vector<int> d{1};
  auto begin() { return d.begin(); } auto end() { return d.end(); }
  auto begin() const { return d.cbegin(); } auto end() const { return d.cend(); }
};
int main() { V v; return *v.cbegin(); }       // cend: return (int)(v.cend() - v.cbegin());
```
## Actual vs expected (`-std=c++23 -O0`)
| compiler | cc | run rc |
|---|---|---|
| gcc 16.2.0 | 0 | 1 (returns *d.begin()==1) |
| clang 23.1.7 (gcc16 headers) | 0 | 1 |
| **ftlc 0.5.5** | **1** | `error: no member function named 'cbegin' in 'V'` (cend: `no member function named 'cend' in 'V'`) |

case.cpp (full positive case) 3-way: gcc=clang run md5 `cf9206147b58de983b618a0135c31a4a` `cbegin=1 type_ok=1 const_cbegin=1 subrange=5 n=3`;
ftlc cc=1 same error. One root cause covers both cbegin and cend — one issue.

## Standard reference
- ISO C++23 [range.view.interface]; cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/view_interface/cbegin.html` and `cend.html`;
- const overload requires `ranges::range<const D>`.

## Dedup
See dedup-search.txt — unrelated to #1388 (ranges::cbegin CPO accepts non-const-only range).
