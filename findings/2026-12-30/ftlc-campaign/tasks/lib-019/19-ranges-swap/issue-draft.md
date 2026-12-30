# Issue draft (candidate — HP must reproduce + re-search before filing)

**Title**: C++23/20: `std::ranges::swap` rejects array operands whose element types differ, although each element pair is ADL-swappable ([range.swap]/4)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0` (`FTLC_NOCACHE=1`); also reproduces at `-std=c++20`

## Minimal repro (repro_min.cpp)
```cpp
#include <ranges>
#include <cstdio>
namespace N {
  struct IntLike { int v; };
  void swap(IntLike& lhs, int& rhs) { int t = lhs.v; lhs.v = rhs; rhs = t; }
  void swap(int& lhs, IntLike& rhs) { swap(rhs, lhs); }
}
int main() {
  N::IntLike g1[3]{{1}, {2}, {3}};
  int g2[3]{4, 5, 6};
  std::ranges::swap(g1, g2);       // [range.swap] heterogeneous array swap, p0896r4 example
  std::printf("%d %d %d\n", g1[0].v, g1[2].v, g2[0]);
}
```

## Expected (gcc 16.2.0 == clang 23.1.7, cc=0 run=0)
```
4 6 1
```

## Observed (ftlc 0.5.5, cc=1)
```
repro_min.cpp:11:3: error: no matching function for call to '__ranges_swap(N::IntLike[3], int[3])'
  note: candidate 'template <class A, class B> __ranges_swap(A&&, B&&)': its requires-clause is not satisfied with A = 'N::IntLike[3]&', B = 'int[3]&'
```

## Why this is a bug
[draft] [range.swap] (P0896R4) says: if `remove_reference_t<T>` and `remove_reference_t<U>` are both arrays of known extent N, `ranges::swap(t, u)` is `swap_ranges` over the elements — the element types need only be swappable, so arrays of different element types are allowed (the standard's own example `IntLike g1[]{1,2,3}; int g2[]{4,5,6}; std::ranges::swap(g1, g2);`). ftlc's `__ranges_swap` constraints demand `swap(*t, *u)` AND a same-extent / same-element path; single-element heterogeneous `std::ranges::swap(IntLike&, int&)` IS accepted by ftlc (control probe, 3-way identical), so only the array form's constraint is wrong.
cppreference page: `en/cpp/utility/ranges/swap.html` (local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/ranges/swap.html`), example lines "IntLike g1[]{1, 2, 3}; int g2[]{4, 5, 6}; std::ranges::swap(g1, g2); // heterogeneous swap supported".

## Dedup
dedup-search.txt -> 0 matching issues (local 1274-issue snapshot + GitHub search). HP re-check before filing.
