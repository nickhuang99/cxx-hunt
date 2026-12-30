// std::cyl_bessel_k / f / l (C++17, [sf.cmath]) — modified Bessel function of the second kind K_nu(x)
// why: K_nu decays exponentially and is the Green's function (Yukawa potential, heat kernel); standardized C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::cyl_bessel_k(0.5, 1.2345)), double>::value, "");
static_assert(std::is_same<decltype(std::cyl_bessel_k(0.5f, 1.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::cyl_bessel_k(0.5L, 1.0L)), long double>::value, "");
int main() {
  std::printf("%.6f %.6f\n", std::cyl_bessel_k(0.5, 1.2345), std::cyl_bessel_k(1.0, 1.0));
  std::printf("%.4f %.4Lf\n", (double)std::cyl_bessel_kf(0.5f, 1.2345f), std::cyl_bessel_kl(0.5L, 1.2345L));
  return 0;
}
