// ranges::reverse_copy (C++20, [alg.reverse] / P0896R4)
// why: non-mutating reverse into an output iterator, returning in_out_result.
//      C++20 has NO projection on reverse_copy.
#include <algorithm>
#include <cstdio>
#include <vector>

int main() {
  // 1) basic
  std::vector<int> v{1, 2, 3, 4};
  std::vector<int> o(4, 0);
  auto r1 = std::ranges::reverse_copy(v, o.begin());
  std::printf("rc out=%ld o=%d,%d,%d,%d src=%d,%d\n", (long)(r1.out - o.begin()),
              o[0], o[1], o[2], o[3], v[0], v[3]);

  // 2) odd length
  std::vector<int> w{5, 6, 7};
  std::vector<int> o2(3, 0);
  std::ranges::reverse_copy(w, o2.begin());
  std::printf("odd=%d,%d,%d\n", o2[0], o2[1], o2[2]);

  // 3) iterator pair form: copy reversed subrange
  std::vector<int> p{1, 2, 3, 4, 5};
  std::vector<int> po(3, 0);
  std::ranges::reverse_copy(p.begin() + 1, p.begin() + 4, po.begin());
  std::printf("iter=%d,%d,%d\n", po[0], po[1], po[2]);

  // 4) empty input
  std::vector<int> e, z;
  auto r4 = std::ranges::reverse_copy(e, z.begin());
  std::printf("empty=%d,%d\n", (int)(r4.in == e.begin()), (int)(r4.out == z.begin()));

  // 5) returned in iterator
  std::printf("ret in=%ld\n", (long)(r1.in - v.begin()));
  return 0;
}
