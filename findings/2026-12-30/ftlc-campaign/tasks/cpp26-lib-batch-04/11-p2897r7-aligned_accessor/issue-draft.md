# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26: std::aligned_accessor is missing from <mdspan>`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P2897R7 [mdspan.accessor.aligned]; __cpp_lib_aligned_accessor 202411L.

## min/min.cpp (minimal repro)
```cpp
#include <mdspan>
int main() { std::aligned_accessor<int, 64> a; (void)a; }
```
**Expected**: gcc 16.2.0 cc=0; case.cpp runs `3 64 1` (md5 b8a9a3b25540ea59266167fecc19de86); clang23+gcc16 libstdc++ headers cc=0
**Got**: ftlc -std=c++26: error: 'std::aligned_accessor' does not name a type; min: use of undeclared identifier 'aligned_accessor'

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
