// std::sph_bessel / f / l (C++17, [sf.cmath]) — spherical Bessel function of the first kind j_n(x)
// why: j_n(x) are the regular radial solutions of the spherical wave equation; standardized in C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::sph_bessel(1, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::sph_bessel(1, 1.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::sph_bessel(1, 1.0L)), long double>::value, "");
int main() {
  const double x = 1.2345;
  std::printf("%.6f %.6f %.6f\n", std::sph_bessel(0, 0.0), std::sph_bessel(1, x), std::sin(x) / (x * x) - std::cos(x) / x);
  std::printf("%.4f %.4Lf\n", (double)std::sph_besself(1, 1.2345f), std::sph_bessell(1, 1.2345L));
  return 0;
}
