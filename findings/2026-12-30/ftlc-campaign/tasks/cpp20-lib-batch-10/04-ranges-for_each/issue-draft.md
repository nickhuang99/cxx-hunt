# issue-draft — ranges::for_each / for_each_n accept a move-only callable — KNOWN #1097, NOT a new issue

**Status**: known open **#1097** ("C++23: ranges::for_each, clamp and swap_ranges omit required constraints").
No new issue. Repro `repro_min.cpp` + `probe_moveonly_fun.cpp`:

```cpp
#include <algorithm>
#include <ranges>
#include <cstdio>
struct F { F()=default; F(const F&)=delete; F(F&&)=default; void operator()(int) const {} };
template<class T> concept HasForEach = requires(int* p, T&& f) { std::ranges::for_each(p, p, static_cast<T&&>(f)); };
template<class T> concept HasForEachN = requires(int* p, T&& f) { std::ranges::for_each_n(p, 1, static_cast<T&&>(f)); };
int main() { std::printf("%d %d\n", HasForEach<F>, HasForEachN<F>); }
```

| compiler | cc | output |
|---|---|---|
| gcc 16.2.0 (-std=c++20) | 0 | `0 0` |
| clang 23.1.7 (GCC16 headers) | 0 | `0 0` |
| **ftlc 0.5.5** | 0 | **`1 1`** (the move-only callable satisfies the concepts) |

ftlc `__ranges_for_each` (ranges.hpp:4467-4481) only constrains the input range and omits the
callable constraint (`indirectly_unary_invocable`, which requires copy_constructible).

Standard: ISO C++20 [alg.foreach] requires `indirectly_unary_invocable<projected<I,Proj>, F>` (which requires
copy_constructible). Same defect family as #1097; not re-filed.
