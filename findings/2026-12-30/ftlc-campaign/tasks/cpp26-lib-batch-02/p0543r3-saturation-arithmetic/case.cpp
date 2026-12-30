#include <numeric>
#include <cstdio>
int main(){
  // P3222R0 renamed to saturating_*; final C++26 names used here
  printf("%d %d %u %d\n", std::saturating_add(7, 8), std::saturating_add(2147483647, 1),
         std::saturating_add(4000000000u, 1000000000u), std::saturating_sub(-2147483647-1, 1));
  printf("%d %u %d %d\n", std::saturating_mul(100000, 100000), std::saturating_mul(4000000000u, 2u),
         std::saturating_div(-2147483647-1, -1), (int)std::saturating_cast<short>(100000));
  constexpr int z = std::saturating_add(3, 4);
  static_assert(z == 7);
  printf("constexpr=%d\n", z);
}
