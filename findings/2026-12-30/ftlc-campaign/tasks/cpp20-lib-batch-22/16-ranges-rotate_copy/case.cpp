// ranges::rotate_copy (C++20, [alg.rotate] / P0896R4)
// why: rotate a copy into an output iterator, returning in_out_result.
//      C++20 has NO projection on rotate_copy.
#include <algorithm>
#include <cstdio>
#include <vector>

int main() {
  // 1) rotate_copy left by 2
  std::vector<int> v{1, 2, 3, 4, 5};
  std::vector<int> o(5, 0);
  auto r1 = std::ranges::rotate_copy(v, v.begin() + 2, o.begin());
  std::printf("rc=%d,%d,%d,%d,%d out=%ld src=%d,%d\n", o[0], o[1], o[2], o[3], o[4],
              (long)(r1.out - o.begin()), v[0], v[1]);

  // 2) middle == begin copies unchanged
  std::vector<int> o2(5, 0);
  std::ranges::rotate_copy(v, v.begin(), o2.begin());
  std::printf("noop=%d,%d,%d,%d,%d\n", o2[0], o2[1], o2[2], o2[3], o2[4]);

  // 3) rotate right by 1
  std::vector<int> o3(5, 0);
  std::ranges::rotate_copy(v, v.end() - 1, o3.begin());
  std::printf("right=%d,%d,%d,%d,%d\n", o3[0], o3[1], o3[2], o3[3], o3[4]);

  // 4) iterator form
  std::vector<int> p{1, 2, 3, 4, 5, 6};
  std::vector<int> po(6, 0);
  std::ranges::rotate_copy(p.begin() + 1, p.begin() + 3, p.begin() + 5, po.begin());
  std::printf("iter=%d,%d,%d,%d,%d,%d\n", po[0], po[1], po[2], po[3], po[4], po[5]);

  // 5) empty input
  std::vector<int> e, z;
  auto r5 = std::ranges::rotate_copy(e, e.begin(), z.begin());
  std::printf("empty=%d,%d\n", (int)(r5.in == e.begin()), (int)(r5.out == z.begin()));
  return 0;
}
