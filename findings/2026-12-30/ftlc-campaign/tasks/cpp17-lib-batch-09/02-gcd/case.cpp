// std::gcd (C++17, P0295R0, [numeric.ops.gcd])
// why: P0295R0 adds constexpr gcd/lcm to <numeric> (no stdlib facility before; users wrote their own).
#include <numeric>
#include <cstdio>
#include <type_traits>
int main(){
  std::printf("%d %d %d\n", std::gcd(12,18), std::gcd(0,5), std::gcd(0,0));
  std::printf("%d %d\n", std::gcd(-12,18), std::gcd(-7,0));
  constexpr int g = std::gcd(24,36);
  std::printf("ce=%d\n", g);
  static_assert(std::is_same<decltype(std::gcd(12,18L)), long>::value, "");
  static_assert(std::is_same<decltype(std::gcd(12u,18)), unsigned>::value, "");
  return 0;
}
