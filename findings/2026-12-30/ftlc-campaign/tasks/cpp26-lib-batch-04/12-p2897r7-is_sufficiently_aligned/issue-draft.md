# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26: std::is_sufficiently_aligned is missing from <memory>`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P2897R7 [ptr.align.is_sufficiently_aligned]; __cpp_lib_is_sufficiently_aligned 202411L.

## min/min.cpp (minimal repro)
```cpp
#include <memory>
int main() { alignas(64) char b[64]{}; return std::is_sufficiently_aligned<64>((void*)b) ? 0 : 1; }
```
**Expected**: gcc 16.2.0 cc=0; case.cpp runs `1 0 1 1` (md5 0008fc87bc938bcf490db1e1edea8435); clang23+gcc16 libstdc++ headers cc=0
**Got**: ftlc -std=c++26: error: use of undeclared identifier 'is_sufficiently_aligned'

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
