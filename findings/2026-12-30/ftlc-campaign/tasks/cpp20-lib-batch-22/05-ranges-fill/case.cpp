// ranges::fill (C++20, [alg.fill] / P0896R4)
// why: range-taking fill returns the end iterator; C++20 has NO projection on
//      fill, but an iterator+sentinel overload is provided alongside the range one.
#include <algorithm>
#include <array>
#include <cstdio>
#include <vector>

struct S { int k; };

int main() {
  // 1) fill a vector
  std::vector<int> v{1, 2, 3, 4};
  auto e1 = std::ranges::fill(v, 7);
  std::printf("fill=%d,%d,%d,%d end=%d\n", v[0], v[1], v[2], v[3], (int)(e1 == v.end()));

  // 2) fill a std::array (borrowed range)
  std::array<int, 3> a{{0, 0, 0}};
  auto e2 = std::ranges::fill(a, 5);
  std::printf("arr=%d,%d,%d end=%d\n", a[0], a[1], a[2], (int)(e2 == a.end()));

  // 3) iterator + sentinel overload: fill only a prefix
  std::vector<int> p{1, 2, 3, 4};
  auto e3 = std::ranges::fill(p.begin(), p.begin() + 2, 9);
  std::printf("iter=%d,%d,%d,%d at=%ld\n", p[0], p[1], p[2], p[3], (long)(e3 - p.begin()));

  // 4) empty range
  std::vector<int> e;
  auto e4 = std::ranges::fill(e, 1);
  std::printf("empty=%d\n", (int)(e4 == e.end()));

  // 5) value of a type convertible to the element
  std::vector<double> d(2, 0.0);
  std::ranges::fill(d, 2.5);
  std::printf("dbl=%.1f,%.1f\n", d[0], d[1]);

  // 6) struct elements (no projection in C++20: whole element assigned)
  std::vector<S> s{{1}, {2}};
  std::ranges::fill(s, S{8});
  std::printf("struct=%d,%d\n", s[0].k, s[1].k);
  return 0;
}
