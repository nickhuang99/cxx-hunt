// std::lcm (C++17, P0295R0, [numeric.ops.lcm])
// why: same paper as gcd; least common multiple in <numeric>, constexpr, common_type result.
#include <numeric>
#include <cstdio>
#include <type_traits>
int main(){
  std::printf("%d %d %d\n", std::lcm(4,6), std::lcm(0,5), std::lcm(-4,6));
  constexpr int l = std::lcm(24,36);
  std::printf("ce=%d\n", l);
  static_assert(std::is_same<decltype(std::lcm(4u,6)), unsigned>::value, "");
  static_assert(std::is_same<decltype(std::lcm(4,6L)), long>::value, "");
  return 0;
}
