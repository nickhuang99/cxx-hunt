# Issue draft (candidate bug — HP must reproduce before filing; root cause known #274)

**Title**: `C++23: contiguous_range<std::vector<bool>> is true (vector<bool> is not a bit-packed specialization; known #274 / docs/differences.md:85)`

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0`

## Summary
[range.concept]/[iterator.concept.iterator] `contiguous_range<R> = random_access_range<R> && contiguous_iterator<iterator_t<R>>`
requires `iter_reference_t<I>` to be a true reference (`contiguous_iterator` requires `is_lvalue_reference_v<iter_reference_t<I>>`).
`std::vector<bool>` is a bit proxy on gcc/clang so `contiguous_range<vector<bool>>` is false. ftlc's `vector<bool>` is a plain
byte vector (documented `docs/differences.md:85 "std::vector<bool> stores one byte per element"`, open #274), so in ftlc
`std::vector<bool>::iterator` is `bool*`, `contiguous_iterator` is true and `contiguous_range<vector<bool>>` is true.

## Minimal repro (repro_min.cpp)
```cpp
#include <ranges>
#include <vector>
static_assert(!std::ranges::contiguous_range<std::vector<bool>>);
int main() {}
```
## Actual vs expected (`-std=c++23 -O0`)
| compiler | cc |
|---|---|
| gcc 16.2.0 | 0 |
| clang 23.1.7 (gcc16 headers) | 0 |
| **ftlc 0.5.5** | **1** (`error: static assertion failed`) |

Observations (vbool.cpp probe): gcc `contiguous_range<vector<bool>>=0`, `contiguous_iterator=0`, `*vb.begin()` is `vector<bool>::reference`;
ftlc `contiguous_range<vector<bool>>=1`, `contiguous_iterator=1`, `*vb.begin()` is plain `bool`.
The positive side (case.cpp) is 3-way identical `ok 1 1 0` md5 `5cf9a8b67bd5d95600f0996b1610680d` (vector/deque/list/valarray/string/span/subrange asserts).

## Standard reference
- ISO C++23 [range.concept] / [iterator.concepts], cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/contiguous_range.html` (example asserts `not CR<std::vector<bool>>`).

## Dedup / relation
See dedup-search.txt — root cause is the known #274 (vector<bool>::reference is bool&) and docs/differences.md:85;
consider closing as a duplicate of #274 rather than a new issue.
