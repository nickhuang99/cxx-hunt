# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26: std::ranges::cache_latest_view / views::cache_latest is missing (<ranges>)`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P3138R5 [range.cache.latest.view]; __cpp_lib_ranges_cache_latest 202411L.

## min/min.cpp (minimal repro)
```cpp
#include <ranges>
#include <vector>
int main() { std::vector<int> v{1, 2, 3}; auto r = std::views::cache_latest(v); (void)r; }
```
**Expected**: gcc 16.2.0 cc=0; case.cpp runs `6 3` (md5 ff967f0745732b7fff718721c9c629d4); clang23+gcc16 libstdc++ headers cc=0
**Got**: ftlc -std=c++26: error: use of undeclared identifier 'views' (no std::views namespace at all in ftlc ranges.hpp); min same

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
