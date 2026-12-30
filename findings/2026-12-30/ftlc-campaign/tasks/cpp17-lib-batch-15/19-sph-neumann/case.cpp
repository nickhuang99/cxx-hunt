// std::sph_neumann / f / l (C++17, [sf.cmath]) — spherical Neumann function n_n(x) (spherical Bessel 2nd kind)
// why: n_n(x) is the singular radial solution of the spherical wave equation (scattering phase shifts); C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::sph_neumann(1, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::sph_neumann(1, 1.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::sph_neumann(1, 1.0L)), long double>::value, "");
int main() {
  const double x = 1.2345;
  std::printf("%.6f %.6f %.6f\n", std::sph_neumann(0, x), -std::cos(x) / x, std::sph_neumann(1, x));
  std::printf("%.6f %.4f\n", -std::cos(x) / (x * x) - std::sin(x) / x, (double)std::sph_neumannf(1, 1.2345f));
  return 0;
}
