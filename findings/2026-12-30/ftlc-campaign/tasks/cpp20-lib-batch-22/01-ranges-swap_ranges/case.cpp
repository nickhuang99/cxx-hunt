// ranges::swap_ranges (C++20, [alg.swap] / P0896R4)
// why: C++20 P0896 adds a range-taking overload of swap_ranges that returns
//      in_in_result so both iterator positions stay available. C++20 has NO
//      projection parameter here (signature takes only the two ranges).
#include <algorithm>
#include <array>
#include <cstdio>
#include <vector>

struct Box {
  int v;
  friend void swap(Box& a, Box& b) { int t = a.v; a.v = b.v; b.v = t; }
};

int main() {
  // 1) unequal sizes: only min(n1,n2) elements are exchanged
  std::vector<int> a{1, 2, 3, 4, 5};
  std::vector<int> b{10, 20, 30};
  auto r = std::ranges::swap_ranges(a, b);
  std::printf("n=%ld tail_a=%d,%d b=%d,%d,%d\n",
              (long)(r.in1 - a.begin()), a[3], a[4], b[0], b[1], b[2]);
  for (int x : a) std::printf("%d ", x);
  std::printf("| ");
  for (int x : b) std::printf("%d ", x);
  std::printf("\n");

  // 2) ADL swap is used (ranges::iter_swap), not element-wise assignment
  std::array<Box, 2> x{{{1}, {2}}}, y{{{7}, {8}}};
  std::ranges::swap_ranges(x, y);
  std::printf("adl=%d,%d,%d,%d\n", x[0].v, x[1].v, y[0].v, y[1].v);

  // 3) different element types (indirectly_swappable)
  std::vector<int> i{1, 2};
  std::vector<long> l{9L, 8L};
  std::ranges::swap_ranges(i, l);
  std::printf("mixed=%d,%d,%ld,%ld\n", i[0], i[1], l[0], l[1]);

  // 4) iterators form: subranges, return positions are the stopped iterators
  std::vector<int> p{1, 2, 3}, q{4, 5, 6};
  auto r4 = std::ranges::swap_ranges(p.begin(), p.begin() + 2, q.begin(), q.end());
  std::printf("iter=%d,%d,%d q=%d,%d,%d at=%ld,%ld\n",
              p[0], p[1], p[2], q[0], q[1], q[2],
              (long)(r4.in1 - p.begin()), (long)(r4.in2 - q.begin()));

  // 5) empty ranges
  std::vector<int> e, e2;
  auto r5 = std::ranges::swap_ranges(e, e2);
  std::printf("empty=%d\n", (int)(r5.in1 == e.end() && r5.in2 == e2.end()));
  return 0;
}
