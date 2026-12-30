# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26: std::is_virtual_base_of / _v is missing from <type_traits>`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P2985R0 std::is_virtual_base_of (BinaryTypeTrait) / _v; __cpp_lib_is_virtual_base_of 202406L. ftlc prelude type_traits.hpp has no such trait.

## min/min.cpp (minimal repro)
```cpp
#include <type_traits>
struct V {}; struct D : virtual V {};
static_assert(std::is_virtual_base_of_v<V, D>);
int main() {}
```
**Expected**: gcc 16.2.0 cc=0; case.cpp runs `1 0 0 1` (md5 462bdaad625befc472367e81efa9a10f); clang23+gcc16 libstdc++ headers cc=0
**Got**: ftlc -std=c++26: use of undeclared identifier 'is_virtual_base_of_v'

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
