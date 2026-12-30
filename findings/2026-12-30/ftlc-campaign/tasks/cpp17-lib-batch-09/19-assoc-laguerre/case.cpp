// std::assoc_laguerre / assoc_laguerref / assoc_laguerrel (C++17, [sf.cmath])
// why: associated Laguerre polynomials from TR 29124, in <cmath>, with double/float/long double forms.
#include <cmath>
#include <cstdio>
#include <type_traits>
int main(){
  printf("%.6f %.6f %.6f\n", std::assoc_laguerre(2,1,0.5), std::assoc_laguerre(0,0,0.5), std::assoc_laguerre(1,1,0.5));
  printf("%.4f\n", (double)std::assoc_laguerref(1, 1, 0.5f));
  static_assert(std::is_same<decltype(std::assoc_laguerre(2,1,0.5)), double>::value, "");
  static_assert(std::is_same<decltype(std::assoc_laguerref(1,1,0.5f)), float>::value, "");
  return 0;
}
