#include <numeric>
#include <cstdio>
#include <limits>
int main(){ printf("%d %d %u\n", (int)std::add_sat(200, 100), (int)std::add_sat(-200, -100), std::add_sat(1u, 2u));
  printf("%d\n", (int)std::add_sat<signed char>(100, 100)); }
