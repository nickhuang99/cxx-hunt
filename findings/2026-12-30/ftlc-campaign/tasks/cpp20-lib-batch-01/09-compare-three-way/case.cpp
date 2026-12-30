#include <compare>
#include <string>
#include <type_traits>
#include <cstdio>
int main() {
  std::strong_ordering a = 1 <=> 2;
  int r = (a < 0) ? -1 : (a > 0 ? 1 : 0);
  auto w = 1.0 <=> 2.0;
  volatile double zero = 0.0;
  auto p = (zero / zero) <=> 1.0;
  auto s = std::string("a") <=> std::string("b");
  printf("r=%d w_lt=%d w_type_weak=%d unordered=%d s=%d\n", r, (int)(w < 0),
         (int)(std::is_same_v<decltype(w), std::weak_ordering>),
         (int)(p == std::partial_ordering::unordered), (int)(s < 0));
  return 0;
}
