DIFF 3 of 4 — ranges::cbegin / cend / crbegin / cdata accept a non-const-only range (ftlc relaxation)

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
Flags: -std=c++20 -O0 ; FTLC_NOCACHE=1

Minimal repro (03-ranges-cbegin/repro_min.cpp; identical shape in 04-ranges-cend, 07-ranges-crbegin, 13-ranges-cdata):
```cpp
#include <ranges>
struct MutOnly {
  int d[2] = {1, 2};
  int* begin() { return d; }       // non-const only
  int* end() { return d + 2; }
};
int main() {
  MutOnly m;
  auto it = std::ranges::cbegin(m);
  (void)it;
  return 0;
}
```
Actual (ftlc): cc=0, run rc=0 (accepts the call); same with cend / crbegin / cdata.
Expected (gcc 16.2.0 / clang 23.1.7): cc=1, e.g.
  gcc: error: no match for call to '(const std::ranges::__access::_CBegin) (MutOnly&)'
  clang: error: no matching function for call to object of type 'const ranges::__access::_CBegin'

Standard: C++20 [range.access.cbegin]/1: cbegin(E) is expression-equivalent to
ranges::begin(static_cast<const T&>(E)) (and cend/crbegin/crend/cdata similarly cast to const T&).
Since MutOnly's begin()/end() are non-const, `const MutOnly&` has no usable begin()/end(), so
std::ranges::cbegin(m) is ill-formed (SFINAE-visible). cppreference local mirror
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/cbegin.html ("A call to ranges::cbegin is
expression-equivalent to ranges::begin(static_cast<const CT&>(t))").

Observed source (ftlc tree /tmp/rysana-os-ftlc-04df8fc, read-only):
  src/rt/prelude/ranges.hpp:4322 templated __ftl_pconst(R& r) returns const_cast<const R&>(r) only
  when __ranges_input_range<const R> holds, otherwise returns the non-const range; __FTL_CACC at :4326
  then calls __ranges_begin/__ranges_rbegin on that result, and __ranges_cdata at :4342 uses the same
  helper. That fallback is why a non-const-only range is accepted instead of being ill-formed.

Consequence: valid-looking code gets a const_iterator/cdata pointer built from a non-const-only type;
at -std=c++20 the program should not compile. gcc and clang both reject (they cast to const T& and
fail in the CPO).

Dedup: GitHub search (rysana-os/ftlc) for "ranges::cbegin", "ranges::cend", "ranges::crbegin",
"ranges::cdata", "cbegin non-const": 0 relevant hits (see dedup-search.txt; the two broad "cbegin"/
"cdata" hits are #835 regex and #377 linking, unrelated). Known #701 is FTM-only and does not cover it.
