// std::clamp (C++17, P0025R1, [alg.clamp])
// why: minimises/maximises in one constant-time callable and returns a reference;
//      hand-written min(max(v,lo),hi) duplicates v.
#include <algorithm>
#include <functional>
#include <cstdio>
#include <type_traits>
struct Rev { bool operator()(int a, int b) const { return a > b; } };
int main(){
  printf("%d %d %d\n", std::clamp(0,1,5), std::clamp(3,1,5), std::clamp(9,1,5));
  printf("custom=%d %d\n", std::clamp(5, 9, 1, std::greater<int>()), std::clamp(5, 5, 5));
  constexpr int c = std::clamp(7, 1, 5);
  printf("ce=%d\n", c);
  int x = 3, lo = 1, hi = 5;
  const int& r = std::clamp(x, lo, hi);
  printf("ref=%d same=%d\n", r, (int)(&r == &x));
  static_assert(std::is_same<decltype(std::clamp(1,2,3)), const int&>::value, "");
  return 0;
}
