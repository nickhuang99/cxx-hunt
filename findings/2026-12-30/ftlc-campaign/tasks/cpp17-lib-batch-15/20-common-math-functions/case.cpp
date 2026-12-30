// Common mathematical functions (C++17 <cmath>, [c.math]): C++17 additions to the common math page
// why: C++17 added the 3-argument std::hypot(x,y,z) (P0030R1) and, with P0226R1, the whole special-function
//      family to <cmath>; math_errhandling / the floating-point classification macros stay the shared C core.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::hypot(1.0, 2.0, 3.0)), double>::value, "");
static_assert(std::is_same<decltype(std::hypot(1.0f, 2.0f, 3.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::hypot(1.0L, 2.0L, 3.0L)), long double>::value, "");
int main() {
  std::printf("%.6f %.4f\n", std::hypot(3.0, 4.0, 12.0), (double)std::hypot(3.0f, 4.0f, 12.0f));
  int q = 0;
  double rq = std::remquo(10.0, 3.0, &q);
  std::printf("%.6f %d\n", rq, q);
  std::printf("%.6f %d %d\n", std::fma(2.0, 3.0, 4.0), std::isgreater(2.0, 1.0), std::isnan(std::sqrt(-1.0)));
  std::printf("%.6f\n", std::cyl_bessel_j(0.0, 1.0));
  return 0;
}
