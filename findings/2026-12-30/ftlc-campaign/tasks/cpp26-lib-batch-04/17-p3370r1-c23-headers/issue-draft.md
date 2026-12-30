# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26: C23 headers <stdckdint.h> and <stdbit.h> are missing`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P3370R1 C23 headers added to C++26 [support.c.headers], [stdckdint.h], [stdbit.h]; __cpp_lib_stdckdint_h 202603L; __cpp_lib_stdbit_h 202603L.

## min/min.cpp (minimal repro)
```cpp
#include <stdckdint.h>
int main() { int r; return ckd_add(&r, 1, 2); }
```
**Expected**: gcc 16.2.0 cc=0; case.cpp runs `1 -2147483648 31` (md5 8263981bd0531697c69301f8149af89b); clang23+gcc16 libstdc++ headers cc=0
**Got**: ftlc -std=c++26: error: use of undeclared identifier 'ckd_add'; case.cpp: use of undeclared identifier 'ckd_add' (no <stdckdint.h>/<stdbit.h>)

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
