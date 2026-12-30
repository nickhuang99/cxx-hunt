# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++26: std::atomic_ref::address() is missing`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 case.cpp -o out && ./out` (and the min repro)
**Standard**: P2835R7 [atomics.ref.generic.general] address() const noexcept -> address-return-type (COPYCV(T,void)*); __cpp_lib_atomic_ref 202411L (ftlc still 201806L).

## min/min.cpp (minimal repro)
```cpp
#include <atomic>
int main() { int x = 0; std::atomic_ref<int> r(x); void* p = r.address(); (void)p; }
```
**Expected**: gcc 16.2.0 cc=0; case.cpp runs `1 5 1` (md5 2b5aa27d53cc3fc666c47e7ba5b63aac); clang23+gcc16 libstdc++ headers cc=0
**Got**: ftlc -std=c++26: error: no member function named 'address' in 'std::atomic_ref<int>'

Not a duplicate (dedup-search.txt): GitHub API search results recorded there.
