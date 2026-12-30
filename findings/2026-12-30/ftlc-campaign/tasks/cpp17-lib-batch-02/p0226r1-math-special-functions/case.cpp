// P0226R1 — mathematical special functions
// ISO: [sf.cmath]; cppreference numeric/special_functions.html
#include <cmath>
#include <cstdio>
#include <type_traits>
int main(){
  std::printf("%.6f %.6f %.6f\n", std::cyl_bessel_j(0.0, 1.0), std::cyl_neumann(0.5, 2.0), std::cyl_bessel_i(1.0, 1.0));
  std::printf("%.6f %.6f %.6f\n", std::beta(2.0, 3.0), std::lgamma(5.0), std::riemann_zeta(2.0));
  std::printf("%.6f %.6f\n", std::comp_ellint_1(0.5), std::comp_ellint_2(0.5));
  std::printf("%.6f %.6f\n", std::expint(1.0), std::sph_bessel(2, 1.0));
  std::printf("%.6f %.6f\n", std::legendre(2, 0.5), std::assoc_laguerre(2, 1, 0.5));
  std::printf("%.6f %.6f\n", std::riemann_zeta(-1.0), std::lgamma(1.0));
  std::printf("nan=%d\n", (int)std::isnan(std::riemann_zeta(1.0)));
  static_assert(std::is_same<decltype(std::cyl_bessel_j(0.0, 1.0)), double>::value, "");
  static_assert(std::is_same<decltype(std::cyl_bessel_j(0.0f, 1.0f)), float>::value, "");
  return 0;
}
