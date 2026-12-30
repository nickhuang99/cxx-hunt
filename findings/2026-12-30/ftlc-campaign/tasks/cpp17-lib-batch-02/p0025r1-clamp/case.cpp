// P0025R1 — std::clamp
// ISO: [alg.clamp]; cppreference algorithm/clamp.html
#include <algorithm>
#include <functional>
#include <string>
#include <cstdio>
int main(){
  int lo = 1, hi = 3, v = 2;
  std::printf("%d %d %d %d\n", std::clamp(0, lo, hi), std::clamp(2, lo, hi), std::clamp(3, 1, 3), std::clamp(5, 1, 3));
  // returns a reference to one of its arguments
  std::printf("refs=%d %d %d\n", (int)(&std::clamp(v, lo, hi) == &v), (int)(&std::clamp(-10, lo, hi) == &lo),
              (int)(&std::clamp(100, lo, hi) == &hi));
  // custom comparator: descending order (lo is the greater bound)
  std::printf("cmp=%d %d %d\n", std::clamp(5, 10, 0, std::greater<int>()),
              std::clamp(15, 10, 0, std::greater<int>()), std::clamp(-1, 10, 0, std::greater<int>()));
  // constexpr clamp
  constexpr int c = std::clamp(7, 1, 5);
  static_assert(c == 5, "");
  constexpr int c2 = std::clamp(3, 1, 5);
  static_assert(c2 == 3, "");
  constexpr int c3 = std::clamp(-2, 1, 5);
  static_assert(c3 == 1, "");
  std::string s = std::clamp(std::string("mmm"), std::string("aaa"), std::string("zzz"));
  std::printf("str=%s\n", s.c_str());
  return 0;
}
