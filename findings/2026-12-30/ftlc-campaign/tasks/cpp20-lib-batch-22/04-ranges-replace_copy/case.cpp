// ranges::replace_copy / ranges::replace_copy_if (C++20, [alg.replace] / P0896R4)
// why: the non-mutating copy forms take a range and an output iterator and return
//      in_out_result; the projection is used for the comparison only.
#include <algorithm>
#include <cstdio>
#include <vector>

struct S { int key; };

int main() {
  std::vector<int> v{1, 3, 5, 3};
  std::vector<int> o(4, 0);

  // 1) replace_copy
  auto r1 = std::ranges::replace_copy(v, o.begin(), 3, 30);
  std::printf("rc=%d,%d,%d,%d src=%d,%d,%d,%d out_end=%d\n",
              o[0], o[1], o[2], o[3], v[0], v[1], v[2], v[3], (int)(r1.out == o.end()));

  // 2) replace_copy_if
  std::vector<int> o2(4, 0);
  std::ranges::replace_copy_if(v, o2.begin(), [](int x) { return x % 2 == 1; }, 0);
  std::printf("rci=%d,%d,%d,%d\n", o2[0], o2[1], o2[2], o2[3]);

  // 3) projection used for the comparison, element copied/replaced whole
  std::vector<int> q{3, -4, 3};
  std::vector<int> qo(3, 0);
  std::ranges::replace_copy(q, qo.begin(), -3, 99, [](int x) { return -x; });
  std::printf("proj=%d,%d,%d\n", qo[0], qo[1], qo[2]);

  // 4) replace_copy_if with projection
  std::vector<S> s{{1}, {2}, {1}};
  std::vector<S> d{{0}, {0}, {0}};
  std::ranges::replace_copy_if(s, d.begin(), [](int k) { return k == 1; }, S{7}, &S::key);
  std::printf("proj_if=%d,%d,%d\n", d[0].key, d[1].key, d[2].key);

  // 5) returned in iterator advances by n
  std::printf("ret in=%ld\n", (long)(r1.in - v.begin()));

  // 6) empty input
  std::vector<int> e, z;
  auto r6 = std::ranges::replace_copy(e, z.begin(), 1, 2);
  std::printf("empty=%d,%d\n", (int)(r6.in == e.begin()), (int)(r6.out == z.begin()));
  return 0;
}
