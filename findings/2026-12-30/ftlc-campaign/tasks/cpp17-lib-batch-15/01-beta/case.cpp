// std::beta / betaf / betal  (C++17, P0226R1, [sf.cmath])
// why: C++17 folds TR 29124 special functions into <cmath>; beta(a,b)=Gamma(a)Gamma(b)/Gamma(a+b)
//      is the normalizing constant of statistics (binomial/beta distributions) without a TR1/Boost dep.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::beta(2.0, 3.0)), double>::value, "");
static_assert(std::is_same<decltype(std::beta(2.0f, 3.0f)), float>::value, "");
int main() {
  std::printf("%.6f %.6f %.6f\n", std::beta(2.0, 3.0), std::beta(1.0, 1.0), std::beta(5.0, 2.0));
  std::printf("%.4f %.4f\n", (double)std::betaf(2.0f, 3.0f), (double)std::betaf(5.0f, 2.0f));
  std::printf("sym=%d\n", (int)(std::beta(2.0, 3.0) == std::beta(3.0, 2.0)));
  return 0;
}
