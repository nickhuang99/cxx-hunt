# Issue draft (candidate bug — HP must reproduce before filing)

**Title**: `C++23: chunk_view (input-only base) outer-iterator / inner-iterator have no operator== with default_sentinel (no sentinel_for)`

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0`

## Summary
[range.chunk.view.input] (P2442R1) defines for `chunk_view<V>` when `V` is input-only:
- `constexpr default_sentinel_t end() const noexcept;` and friend `operator==(const outer-iterator&, default_sentinel_t)`;
- inner-iterator `operator==(const inner-iterator&, default_sentinel_t)` and its block's `end()` returns `default_sentinel_t`.
ftlc's input-range chunk path uses `__ftl_in_outer_it` / `__ftl_in_inner_it` (`src/rt/prelude/ranges.hpp:1481-1542`) which only
define `operator==` against another iterator of the same type, and the inner block's `end()` is a `__ftl_in_inner_it`, not
`default_sentinel`. So `it != std::default_sentinel` fails to compile, and `std::sentinel_for<std::default_sentinel_t, OI>`
is false — while `views::chunk` itself (range-for) works.

## Minimal repro (repro_min.cpp)
```cpp
#include <ranges>
#include <sstream>
#include <iterator>
int main() {
  auto s = std::istringstream{"ABC"};
  auto c = std::ranges::istream_view<char>(s) | std::views::chunk(2);
  auto it = c.begin();
  return it != std::default_sentinel;          // outer; inner: (*c.begin()).begin() != std::default_sentinel
}
```
## Actual vs expected (`-std=c++23 -O0`)
| compiler | cc | run |
|---|---|---|
| gcc 16.2.0 | 0 | rc=1 (it != sentinel is true) |
| clang 23.1.7 (gcc16 headers) | 0 | rc=1 |
| **ftlc 0.5.5** | **1** | `repro_min.cpp:10:13: error: invalid operands '__ftl_in_outer_it<...>' and 'std::default_sentinel_t' to binary 'operator!='` |

case.cpp (range-for loop, 3-way identical md5 `f3c8e70720e0c0ff22ddb4407e9bb6a8` `[ABCD] [EFGH] [IJ] n=3`) shows the working path;
the failure is only the default_sentinel comparison + `sentinel_for` concept (static_assert line 13). The same root cause
hits the inner-iterator (see ../13-chunk-inner-iterator) — file as ONE issue covering both.

## Standard reference
- ISO C++23 [range.chunk.view.input] `/mnt/sda3/diabloforum/cxx-2026-12-02/range.chunk.view.input.html`; [range.chunk.outer.iter] `range.chunk.outer.iter.html`;
- cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/chunk_view/outer_iterator.html` (non-member `operator== (C++23) compares the iterator with default sentinel`).

## Dedup
See dedup-search.txt — no existing issue.
