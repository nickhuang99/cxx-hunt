# Draft issue — chunk_view::iterator operator<=> rejected (synthesized <=> falls back onto value_type)

**Repo**: rysana-os/ftlc | **Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8 | **Flags**: `-std=c++23 -O0`

### Summary
C++23 [range.chunk.fwd.iter] (6) (P2442R1) defines
`friend constexpr auto operator<=>(const /*iterator*/& x, const /*iterator*/& y) requires ranges::random_access_range<Base> && std::three_way_comparable<ranges::iterator_t<Base>>;`
for the forward_range `chunk_view::iterator`. ftlc's iterator is `__chunk_it<I> = __stride_it<I, true>` (ranges.hpp:849-915),
which defines only `operator<` + the `__FTL_REL_FROM_LT` macro (`>`, `<=`, `>=`) and no `operator<=>`.
Comparing two iterators with `<=>` fails, and the diagnostic names the *value_type* (`__subrange_view<int*, false>`) because
the compiler's synthesized `<=>` candidate ends up applied to the dereferenced chunk views.
All six relational operators (`== != < > <= >=`) work on ftlc; only `<=>` fails.
gcc 16.2.0 and clang 23.1.7 accept and print `cmp=-1`.

### Minimal repro (`min/repro_chunk_iter_spaceship.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <compare>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto ch = v | std::views::chunk(3);
  auto a = ch.begin(); auto b = a; ++b;
  auto c = a <=> b;
  std::printf("cmp=%d\n", c < 0 ? -1 : c > 0 ? 1 : 0);
  return 0;
}
```

### Actual vs expected (`-std=c++23 -O0`)
| compiler | compile rc | run | stdout |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `cmp=-1` |
| clang 23.1.7 (libstdc++ 16.2.0 headers) | 0 | 0 | `cmp=-1` |
| **ftlc 0.5.5** | **1** | n/a | `error: invalid operands '__subrange_view<int*, false>' and '__subrange_view<int*, false>' to binary 'operator<'` |

### Standard reference
- C++23 [range.chunk.fwd.iter] operator<=> — cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/chunk_view/iterator/operator_cmp.html`.

### Dedup (see dedup-search.txt)
- `chunk spaceship` → 0; `chunk_view operator` → 2 (#1399, #1522 — different defects); `three_way_comparable` → 2 (unrelated).
