// ranges::reverse (C++20, [alg.reverse] / P0896R4)
// why: range-taking reverse returns the end iterator; C++20 has NO projection on
//      reverse, but an iterator+sentinel overload exists alongside the range one.
#include <algorithm>
#include <array>
#include <cstdio>
#include <string>
#include <vector>

int main() {
  // 1) odd length
  std::vector<int> a{1, 2, 3, 4, 5};
  auto e1 = std::ranges::reverse(a);
  std::printf("odd=%d,%d,%d,%d,%d end=%d\n", a[0], a[1], a[2], a[3], a[4], (int)(e1 == a.end()));

  // 2) even length
  std::array<int, 4> b{{1, 2, 3, 4}};
  std::ranges::reverse(b);
  std::printf("even=%d,%d,%d,%d\n", b[0], b[1], b[2], b[3]);

  // 3) iterator pair form: reverse only a prefix
  std::vector<int> p{1, 2, 3, 4, 5};
  std::ranges::reverse(p.begin(), p.begin() + 3);
  std::printf("iter=%d,%d,%d,%d,%d\n", p[0], p[1], p[2], p[3], p[4]);

  // 4) non-trivially-copyable element (swap via ADL)
  std::vector<std::string> s{"a", "bb", "ccc"};
  std::ranges::reverse(s);
  std::printf("str=%s,%s,%s\n", s[0].c_str(), s[1].c_str(), s[2].c_str());

  // 5) empty and single element
  std::vector<int> e;
  std::ranges::reverse(e);
  std::vector<int> one{42};
  std::ranges::reverse(one);
  std::printf("empty=%d one=%d\n", (int)e.empty(), one[0]);
  return 0;
}
