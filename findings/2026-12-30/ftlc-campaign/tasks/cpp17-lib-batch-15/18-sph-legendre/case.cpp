// std::sph_legendre / f (C++17, [sf.cmath]) — associated Legendre polynomial Y_l^m(theta, 0)
// why: Y_l^m is the angular part of the spherical harmonics (atomic orbitals, antenna patterns); C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::sph_legendre(3, 0, 1.2345)), double>::value, "");
static_assert(std::is_same<decltype(std::sph_legendre(3, 0, 1.0f)), float>::value, "C++17 float overload must return float");
int main() {
  const double x = 1.2345;
  const double pi = 3.14159265358979323846;
  std::printf("%.6f %.6f %.6f\n", std::sph_legendre(0, 0, 0.0), std::sph_legendre(3, 0, x),
              0.25 * std::sqrt(7 / pi) * (5 * std::pow(std::cos(x), 3) - 3 * std::cos(x)));
  std::printf("%.4f\n", (double)std::sph_legendref(3, 0, 1.2345f));
  return 0;
}
