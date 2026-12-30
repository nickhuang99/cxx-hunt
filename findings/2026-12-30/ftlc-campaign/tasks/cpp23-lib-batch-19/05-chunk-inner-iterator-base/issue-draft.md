# Draft issue — chunk_view::inner-iterator has no base() member (input-range chunk)

**Repo**: rysana-os/ftlc | **Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8 | **Flags**: `-std=c++23 -O0`

### Summary
C++23 [range.chunk.inner.iter] (P2442R1) defines
`constexpr const ranges::iterator_t<V>& base() const &;`
for `chunk_view::inner-iterator` (the input-range flavour).
ftlc's `__ftl_in_inner_it` (src/rt/prelude/ranges.hpp:1481-1507) has no `base()` member (the forward_range flavour
`__stride_it::base()` at ranges.hpp:855 does), so `*it.base()` fails with `no member function named 'base'`.
gcc 16.2.0 and clang 23.1.7 accept and print `base=A`.

### Minimal repro (`min/repro_chunk_inner_base_min.cpp`)
```cpp
#include <ranges>
#include <sstream>
#include <cstdio>
int main(){
  std::istringstream iss{"ABCDEFGHIJ"};
  auto ch = std::ranges::istream_view<char>(iss) | std::views::chunk(4);
  auto blk = *ch.begin();
  auto i = blk.begin();
  std::printf("base=%c\n", *i.base());
  return 0;
}
```

### Actual vs expected (`-std=c++23 -O0`)
| compiler | compile rc | run | stdout |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `base=A` |
| clang 23.1.7 (libstdc++ 16.2.0 headers) | 0 | 0 | `base=A` |
| **ftlc 0.5.5** | **1** | n/a | `error: no member function named 'base' in '__ftl_in_inner_it<...>'` |

### Standard reference
- C++23 [range.chunk.inner.iter] base() — cppreference local mirror
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/chunk_view/inner_iterator/base.html`.

### Dedup (see dedup-search.txt)
- `chunk_view base` → 3 (#1368, #1399, #1522 — all different defects); `inner-iterator base` → 2 (#1399, #833).
- Same *family* as #1521 (enumerate_view::iterator has no base()) but a different iterator class — worth linking in the issue.
