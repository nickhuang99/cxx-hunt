DIFF 1 of 4 — ranges::rend (order-dependent failure of ranges::rbegin on an array after ranges::rend)

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
Flags: -std=c++20 -O0 ; FTLC_NOCACHE=1

Minimal repro (06-ranges-rend/repro_min.cpp):
```cpp
#include <ranges>
int main() {
  int a[3] = {1, 2, 3};
  (void)std::ranges::rend(a);
  (void)std::ranges::rbegin(a);
  return 0;
}
```
Actual (ftlc): cc=1
  error: no matching function for call to '__ranges_rbegin(int[3])'
Expected (gcc 16.2.0 / clang 23.1.7 with GCC16 libstdc++ headers): cc=0, run rc=0, empty stdout.

Control: swapping the two statements compiles and runs on all three compilers (rbegin-then-rend is fine).
Control: on a class type with member begin()/end() the same rend-then-rbegin sequence compiles on ftlc (measured).
Control: rend alone, or rend-then-begin, is fine on ftlc. Only rend(array)-before-rbegin(array) triggers it.
So the ftlc front end resolves `std::ranges::rend(array)` to a template form that instantiates/specialises
`__ranges_rbegin(int[3])` early (or poisons the overload set), and the later explicit call finds no match.

Standard: C++20 [range.access.rend]/2.5 and [range.access.rbegin]/2.5 (both are CPOs over
bidirectional ranges; order of independent statements in a TU has no semantic effect);
cppreference local mirror /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/rend.html and rbegin.html.

Impact: real code that calls ranges::rend(r) before ranges::rbegin(r) (or a helper that calls rend first,
then a loop using rbegin) fails to compile on ftlc only. The failure surfaces as a bogus
"no matching function for call to '__ranges_rbegin(int[3])'" naming an internal helper.

Dedup: GitHub search (rysana-os/ftlc) for "ranges::rend", "ranges::rbegin", "rend ranges", "rbegin array":
no matching open issue (see dedup-search.txt). Known #1385 (vector iterator = int*) and #701 (FTM) do not cover this.
