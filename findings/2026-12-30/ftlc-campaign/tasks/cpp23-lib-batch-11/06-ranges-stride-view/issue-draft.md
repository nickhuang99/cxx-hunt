# Issue draft (candidate bug — HP must reproduce before filing)

**Title**: `C++23: std::ranges::stride_view / chunk_view / slide_view / cartesian_product_view are not nameable types`

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0`

## Summary
The C++23 range adaptor class templates `std::ranges::stride_view<V>`, `chunk_view<V>`, `slide_view<V>`,
`cartesian_product_view<Vs...>` are public names in `<ranges>` ([range.stride.view], [range.chunk.view.*], [range.slide.view],
[range.cartesian.view]; P1899R3 / P2442R1 / P2374R4). `views::stride`/`chunk`/`slide`/`cartesian_product` work in ftlc,
but naming the underlying class template fails: ftlc keeps them as internal `__stride_view` / `__chunk_view` /
`__slide_view` (`src/rt/prelude/ranges.hpp:916,1440,1591`) and has no `std::ranges::*_view` alias at all, so the
compiler says `use of undeclared identifier 'ranges'` (the whole `std::ranges` qualified name lookup fails — it
suggests `std::range`). Same class of defect as open #1366 (`std::ranges::elements_of` not nameable).

## Minimal repro (repro_min.cpp)
```cpp
#include <ranges>
#include <vector>
int main() { std::vector<int> v{1, 2, 3}; std::ranges::stride_view<std::views::all_t<std::vector<int>&>> sv(v, 2); (void)sv; return 0; }
```
## Actual vs expected (`-std=c++23 -O0`)
| compiler | cc | stdout/err |
|---|---|---|
| gcc 16.2.0 | 0 | runs rc=0 |
| clang 23.1.7 (gcc16 headers) | 0 | runs rc=0 |
| **ftlc 0.5.5** | **1** | `repro_min.cpp:4:48: error: use of undeclared identifier 'ranges'` |

Probes (all gcc=0/ftlc=1): `stride_view` (T16), `chunk_view` (T17), `slide_view` (T18), `cartesian_product_view` (T15).
Note `enumerate_view`, `adjacent_view`, `as_const_view` are also not nameable — check whether separate reports exist.

## Standard reference
- ISO C++23 [range.stride.view] (`template<input_range V> requires view<V> class stride_view : public view_interface<stride_view<V>> ...`), local `/mnt/sda3/diabloforum/cxx-2026-12-02/range.stride.view.html`;
- [range.cartesian.view] `/mnt/sda3/diabloforum/cxx-2026-12-02/range.cartesian.view.html`; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view.html`.

## Dedup
See dedup-search.txt — no existing issue; related #1366 (same theme).
