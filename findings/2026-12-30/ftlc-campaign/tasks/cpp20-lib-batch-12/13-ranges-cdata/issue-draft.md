DIFF 4 of 4 — ranges::cdata accepts a non-const-only range (same root cause as DIFF 3)

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
Flags: -std=c++20 -O0 ; FTLC_NOCACHE=1

Minimal repro (13-ranges-cdata/repro_min.cpp):
```cpp
#include <ranges>
struct MutOnly {
  int d[2] = {1, 2};
  int* begin() { return d; }
  int* end() { return d + 2; }
};
int main() {
  MutOnly m;
  auto p = std::ranges::cdata(m);
  (void)p;
  return 0;
}
```
Actual (ftlc): cc=0, run rc=0.
Expected (gcc 16.2.0 / clang 23.1.7): cc=1 ("no match for call to '(const std::ranges::__access::_CData) (MutOnly&)'").

Standard: C++20 [range.prim.cdata]/1: cdata(E) is expression-equivalent to
ranges::data(static_cast<const T&>(E)); const MutOnly& is not a contiguous range.
cppreference local mirror /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/cdata.html.

Root cause: same `__ftl_pconst` fallback as DIFF 3 (src/rt/prelude/ranges.hpp:4322, __ranges_cdata :4342).
Note: the positive path of cdata is fine on all three (case.cpp three-way cc=0 / same md5); only the
non-const-only range negative case diverges.
