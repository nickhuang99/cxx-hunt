// ranges::remove_copy / ranges::remove_copy_if (C++20, [alg.remove] / P0896R4)
// why: non-mutating copy forms returning in_out_result, with projections.
#include <algorithm>
#include <cstdio>
#include <vector>

struct S { int key; };

int main() {
  // 1) remove_copy
  std::vector<int> v{1, 2, 3, 2, 4};
  std::vector<int> o(5, 0);
  auto r1 = std::ranges::remove_copy(v, o.begin(), 2);
  std::printf("rc out=%ld o=%d,%d,%d,%d,%d\n", (long)(r1.out - o.begin()),
              o[0], o[1], o[2], o[3], o[4]);

  // 2) remove_copy_if
  std::vector<int> o2(5, 0);
  auto r2 = std::ranges::remove_copy_if(v, o2.begin(), [](int x) { return x <= 2; });
  std::printf("rci out=%ld o2=%d,%d,%d,%d,%d\n", (long)(r2.out - o2.begin()),
              o2[0], o2[1], o2[2], o2[3], o2[4]);

  // 3) source unchanged
  std::printf("src=%d,%d,%d,%d,%d\n", v[0], v[1], v[2], v[3], v[4]);

  // 4) projection
  std::vector<S> s{{1}, {2}, {1}};
  std::vector<S> d{{0}, {0}, {0}};
  std::ranges::remove_copy(s, d.begin(), 1, &S::key);
  std::ranges::remove_copy_if(s, d.begin(), [](int k) { return k != 2; }, &S::key);
  std::printf("proj=%d,%d,%d\n", d[0].key, d[1].key, d[2].key);

  // 5) empty input
  std::vector<int> e, z;
  auto r5 = std::ranges::remove_copy(e, z.begin(), 1);
  std::printf("empty=%d,%d\n", (int)(r5.in == e.begin()), (int)(r5.out == z.begin()));
  return 0;
}
