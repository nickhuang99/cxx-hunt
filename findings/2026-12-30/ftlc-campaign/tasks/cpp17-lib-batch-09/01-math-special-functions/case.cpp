// Mathematical special functions (C++17, [sf.cmath] / [sf.cmath] synopsis)
// why: C++17 adopts TR 29124 special functions (Bessel, beta, zeta, elliptic integrals,
//      Laguerre/Legendre/Hermite) into <cmath> so scientific code no longer needs TR1/Boost.
#include <cmath>
#include <cstdio>
#include <type_traits>
int main(){
  std::printf("%.6f %.6f %.6f\n", std::cyl_bessel_j(0.0, 1.0), std::cyl_neumann(0.5, 2.0), std::cyl_bessel_i(1.0, 1.0));
  std::printf("%.6f %.6f %.6f\n", std::beta(2.0, 3.0), std::riemann_zeta(2.0), std::expint(1.0));
  std::printf("%.6f %.6f\n", std::comp_ellint_1(0.5), std::comp_ellint_2(0.5));
  std::printf("%.6f %.6f\n", std::sph_bessel(2, 1.0), std::sph_neumann(2, 1.0));
  std::printf("%.6f %.6f\n", std::legendre(2, 0.5), std::hermite(2, 0.5));
  std::printf("nan=%d\n", (int)std::isnan(std::riemann_zeta(1.0)));
  static_assert(std::is_same<decltype(std::cyl_bessel_j(0.0, 1.0)), double>::value, "");
  static_assert(std::is_same<decltype(std::cyl_bessel_j(0.0f, 1.0f)), float>::value, "");
  return 0;
}
