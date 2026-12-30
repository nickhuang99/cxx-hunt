# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26: std::philox_engine / std::philox4x32 is missing from <random>`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P2075R6 [rand.philox]/rand.predef (philox_engine, philox4x32, philox4x64); __cpp_lib_philox_engine 202406L. ftlc prelude random.hpp has no philox (grep 0 hits).

## min/philox4x32.cpp (minimal repro)
```cpp
#include <random>
int main() { std::philox4x32 e(1); return (int)(e() & 1); }
```
**Expected**: gcc 16.2.0 cc=0 (case.cpp runs: `2632642643 2632642643 1463989207 1 0 4294967295`; clang23+gcc16 libstdc++ headers cc=0 same output)
**Got**: ftlc -std=c++26: case.cpp:7:18: error: 'std::philox_engine' does not name a type; min: use of undeclared identifier 'philox4x32'

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
