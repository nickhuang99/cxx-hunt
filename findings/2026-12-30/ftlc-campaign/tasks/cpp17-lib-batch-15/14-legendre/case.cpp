// std::legendre / f (C++17, [sf.cmath]) — Legendre polynomial P_l(x)
// why: P_l are the angular solutions of Laplace's equation (multipole expansion); standardized C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::legendre(0, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::legendre(0, 1.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::legendre(3, 0.25f)), float>::value, "C++17 float overload must return float");
int main() {
  std::printf("%.6f %.6f %.6f\n", std::legendre(0, 0.25), std::legendre(3, 0.25), std::legendre(4, 0.25));
  std::printf("%.4f %.6f\n", (double)std::legendref(3, 0.25f), std::legendre(2, 0.5));
  return 0;
}
