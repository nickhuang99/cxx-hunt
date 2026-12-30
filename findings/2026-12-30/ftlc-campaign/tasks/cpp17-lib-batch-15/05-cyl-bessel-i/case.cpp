// std::cyl_bessel_i / f / l (C++17, [sf.cmath]) — modified Bessel function of the first kind I_nu(x)
// why: I_nu solves the modified Bessel ODE (heat conduction, diffusion, plasma physics); standardized C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::cyl_bessel_i(0.0, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::cyl_bessel_i(0.0f, 1.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::cyl_bessel_i(0.0L, 1.0L)), long double>::value, "");
int main() {
  std::printf("%.6f %.6f %.6f\n", std::cyl_bessel_i(0.0, 1.0), std::cyl_bessel_i(1.0, 1.0), std::cyl_bessel_i(0.0, 0.0));
  std::printf("%.4f %.4Lf\n", (double)std::cyl_bessel_if(1.0f, 1.0f), std::cyl_bessel_il(1.0L, 1.0L));
  return 0;
}
