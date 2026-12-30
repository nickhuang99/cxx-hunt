// ranges::unique_copy (C++20, [alg.unique] / P0896R4)
// why: non-mutating copy dropping consecutive duplicates, returning
//      in_out_result; signature is (r, result, comp, proj).
#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

struct S { int key; };

int main() {
  // 1) basic
  std::vector<int> v{1, 1, 2, 2, 3, 1};
  std::vector<int> o(6, 0);
  auto r1 = std::ranges::unique_copy(v, o.begin());
  std::printf("uc out=%ld o=%d,%d,%d,%d\n", (long)(r1.out - o.begin()), o[0], o[1], o[2], o[3]);

  // 2) predicate
  std::vector<int> w{1, 11, 2, 22, 3};
  std::vector<int> o2(5, 0);
  auto r2 = std::ranges::unique_copy(w, o2.begin(), [](int a, int b) { return a % 10 == b % 10; });
  std::printf("pred out=%ld o2=%d,%d,%d\n", (long)(r2.out - o2.begin()), o2[0], o2[1], o2[2]);

  // 3) projection: comp defaults to ranges::equal_to, proj is the 4th parameter
  std::vector<S> s{{1}, {1}, {2}};
  std::vector<S> d{{0}, {0}, {0}};
  std::ranges::unique_copy(s, d.begin(), std::ranges::equal_to{}, &S::key);
  std::printf("proj=%d,%d,%d\n", d[0].key, d[1].key, d[2].key);

  // 4) source untouched
  std::printf("src=%d,%d,%d,%d,%d,%d\n", v[0], v[1], v[2], v[3], v[4], v[5]);

  // 5) iterator pair form
  std::vector<int> p{9, 9, 8};
  std::vector<int> po(3, 0);
  std::ranges::unique_copy(p.begin(), p.end(), po.begin());
  std::printf("iter=%d,%d,%d\n", po[0], po[1], po[2]);

  // 6) empty input
  std::vector<int> e, z;
  auto r6 = std::ranges::unique_copy(e, z.begin());
  std::printf("empty=%d,%d\n", (int)(r6.in == e.begin()), (int)(r6.out == z.begin()));
  return 0;
}
