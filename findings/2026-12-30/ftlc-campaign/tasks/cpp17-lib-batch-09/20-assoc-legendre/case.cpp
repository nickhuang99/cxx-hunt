// std::assoc_legendre / assoc_legendref / assoc_legendrel (C++17, [sf.cmath])
// why: associated Legendre functions (l,m,x) with double/float/long double forms from TR 29124.
#include <cmath>
#include <cstdio>
#include <type_traits>
int main(){
  printf("%.6f %.6f %.6f\n", std::assoc_legendre(2,1,0.5), std::assoc_legendre(0,0,0.5), std::assoc_legendre(1,1,0.5));
  printf("%.4f\n", (double)std::assoc_legendref(1, 1, 0.5f));
  static_assert(std::is_same<decltype(std::assoc_legendre(2,1,0.5)), double>::value, "");
  static_assert(std::is_same<decltype(std::assoc_legendref(1,1,0.5f)), float>::value, "");
  return 0;
}
