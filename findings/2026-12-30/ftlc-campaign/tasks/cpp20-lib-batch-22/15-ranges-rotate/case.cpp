// ranges::rotate (C++20, [alg.rotate] / P0896R4)
// why: range-taking rotate returns a subrange describing where the old first
//      element ended up, so callers can locate the rotation boundary.
//      C++20 has NO projection on rotate.
#include <algorithm>
#include <cstdio>
#include <vector>

int main() {
  // 1) rotate left by 2
  std::vector<int> v{1, 2, 3, 4, 5};
  auto r1 = std::ranges::rotate(v, v.begin() + 2);
  std::printf("rot=%d,%d,%d,%d,%d at=%ld\n", v[0], v[1], v[2], v[3], v[4],
              (long)(r1.begin() - v.begin()));

  // 2) rotate with middle == begin (no-op)
  std::vector<int> w{1, 2, 3};
  std::ranges::rotate(w, w.begin());
  std::printf("noop=%d,%d,%d\n", w[0], w[1], w[2]);

  // 3) rotate with middle == end (no-op)
  std::ranges::rotate(w, w.end());
  std::printf("noop2=%d,%d,%d\n", w[0], w[1], w[2]);

  // 4) rotate right by 1 (middle = end-1)
  std::ranges::rotate(w, w.end() - 1);
  std::printf("right=%d,%d,%d\n", w[0], w[1], w[2]);

  // 5) iterator form: rotate a subrange inside a longer range
  std::vector<int> p{1, 2, 3, 4, 5, 6};
  auto r5 = std::ranges::rotate(p.begin() + 1, p.begin() + 3, p.begin() + 5);
  std::printf("iter=%d,%d,%d,%d,%d,%d at=%ld\n", p[0], p[1], p[2], p[3], p[4], p[5],
              (long)(r5.begin() - p.begin()));

  // 6) single element
  std::vector<int> one{7};
  auto r6 = std::ranges::rotate(one, one.begin());
  std::printf("one=%d len=%ld\n", one[0], (long)r6.size());

  // 7) empty
  std::vector<int> e;
  std::ranges::rotate(e, e.begin());
  std::printf("empty=%d\n", (int)e.empty());
  return 0;
}
