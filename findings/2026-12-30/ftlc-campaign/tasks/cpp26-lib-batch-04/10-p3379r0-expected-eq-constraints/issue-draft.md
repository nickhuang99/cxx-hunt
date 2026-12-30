# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26: std::expected equality operators are not constrained (P3379R0) — std::equality_comparable<expected<NoEq,int>> is true`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P3379R0 [expected.object.eq]: operator== constrained on `*x == *y` and `x.error() == y.error()` being well-formed & convertible to bool. ftlc vocabulary.hpp expected operators (lines ~1096-1103, 1256-1259) have no requires clauses.

## min/min.cpp (minimal repro)
```cpp
#include <expected>
#include <concepts>
struct NoEq { int v; bool operator==(const NoEq&) const = delete; };
static_assert(!std::equality_comparable<std::expected<NoEq, int>>);
int main() {}
```
**Expected**: gcc 16.2.0 cc=0; case.cpp runs `0 1 1 0` (md5 6c78353520212687a6cdb7c7529b7c42); clang23+gcc16 libstdc++ headers (control) cc=0 same
**Got**: ftlc -std=c++26: min cc=1 static assertion failed; case.cpp cc=0 prints `0 1 1 1` (equality_comparable true)

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
