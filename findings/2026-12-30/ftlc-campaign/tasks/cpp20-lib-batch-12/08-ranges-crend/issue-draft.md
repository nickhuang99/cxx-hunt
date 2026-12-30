DIFF 2 of 4 — ranges::crend (order-dependent failure of ranges::crbegin after ranges::crend on an array)

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
Flags: -std=c++20 -O0 ; FTLC_NOCACHE=1

Minimal repro (08-ranges-crend/repro_min.cpp):
```cpp
#include <ranges>
#include <cstdio>
int main() {
  int a[3] = {5, 6, 7};
  auto cre = std::ranges::crend(a);
  auto crb = std::ranges::crbegin(a);
  std::printf("%ld\n", (long)(cre - crb));
  return 0;
}
```
Actual (ftlc): cc=1
  error: no matching function for call to '__ranges_rbegin(const int[3])'
Expected (gcc 16.2.0 / clang 23.1.7): cc=0, run rc=0, stdout "3".

Same root cause as the ranges::rend DIFF: a const-qualified array triggers it too (the const reverse CPO
delegates to __ranges_rbegin). Swapping the statements (crbegin then crend) compiles on all three.
On std::vector the same sequence compiles on ftlc (class type with member rbegin).

Standard: C++20 [range.access.crend] / [range.access.crbegin] (cppreference local mirror
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/crend.html).

Dedup: GitHub search (rysana-os/ftlc) "ranges::crend", "crbegin": 0 hits (dedup-search.txt).
Report as one issue together with the ranges::rend case (same underlying resolution bug).
