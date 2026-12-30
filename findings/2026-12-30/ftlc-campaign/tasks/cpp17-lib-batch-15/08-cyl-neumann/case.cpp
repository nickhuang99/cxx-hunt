// std::cyl_neumann / f / l (C++17, [sf.cmath]) — Bessel function of the second kind Y_nu(x)
// why: Y_nu is the second independent solution of Bessel's equation (vanishes at infinity, singular at 0); C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::cyl_neumann(0.5, 2.0)), double>::value, "");
static_assert(std::is_same<decltype(std::cyl_neumann(0.5f, 2.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::cyl_neumann(0.5L, 2.0L)), long double>::value, "");
int main() {
  std::printf("%.6f %.6f\n", std::cyl_neumann(0.0, 1.0), std::cyl_neumann(0.5, 2.0));
  std::printf("%.4f %.4Lf\n", (double)std::cyl_neumannf(0.5f, 2.0f), std::cyl_neumannl(0.5L, 2.0L));
  return 0;
}
