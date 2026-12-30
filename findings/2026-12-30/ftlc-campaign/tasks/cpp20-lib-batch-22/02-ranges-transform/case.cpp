// ranges::transform (C++20, [alg.transform] / P0896R4)
// why: range-taking overloads of transform return unary_transform_result /
//      binary_transform_result (in_out_result / in_in_out_result) so callers
//      keep every iterator without a separate begin() pair.
#include <algorithm>
#include <cstdio>
#include <vector>

struct Box { int v; };

int main() {
  std::vector<int> in{1, 2, 3, 4};
  std::vector<int> out(4, 0);

  // 1) unary with output iterator
  auto r1 = std::ranges::transform(in, out.begin(), [](int x) { return x * x; });
  std::printf("unary=%ld out=%d,%d,%d,%d\n", (long)(r1.out - out.begin()),
              out[0], out[1], out[2], out[3]);

  // 2) binary
  std::vector<int> a{1, 2, 3}, b{10, 20, 30};
  std::vector<int> c(3, 0);
  auto r2 = std::ranges::transform(a, b, c.begin(), [](int x, int y) { return x + y; });
  std::printf("binary=%d c=%d,%d,%d\n", (int)(r2.out == c.end()), c[0], c[1], c[2]);

  // 3) projection: op receives proj(*it); projection is the LAST argument
  std::vector<Box> v{{1}, {2}, {3}};
  std::vector<int> p(3, 0);
  std::ranges::transform(v, p.begin(), [](int x) { return x + 10; }, &Box::v);
  std::printf("proj=%d,%d,%d\n", p[0], p[1], p[2]);

  // 4) in-place: output iterator inside the same range
  std::vector<int> w{1, 2, 3};
  std::ranges::transform(w, w.begin(), [](int x) { return -x; });
  std::printf("inplace=%d,%d,%d\n", w[0], w[1], w[2]);

  // 5) empty range returns the start iterators
  std::vector<int> e, eo;
  auto r5 = std::ranges::transform(e, eo.begin(), [](int x) { return x; });
  std::printf("empty=%d\n", (int)(r5.in == e.begin() && r5.out == eo.begin()));

  // 6) result struct carries the advanced input iterator
  auto r6 = std::ranges::transform(a, c.begin(), [](int x) { return -x; });
  std::printf("ret=%ld,%ld\n", (long)(r6.in - a.begin()), (long)(r6.out - c.begin()));
  return 0;
}
