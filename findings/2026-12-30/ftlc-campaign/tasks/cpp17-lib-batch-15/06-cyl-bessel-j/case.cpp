// std::cyl_bessel_j / f / l (C++17, [sf.cmath]) — Bessel function of the first kind J_nu(x)
// why: J_nu is the standard solution of Bessel's equation (wave guides, drum modes); P0226R1 into <cmath>.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::cyl_bessel_j(0.0, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::cyl_bessel_j(0.0f, 1.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::cyl_bessel_j(0.0L, 1.0L)), long double>::value, "");
int main() {
  std::printf("%.6f %.6f %.6f\n", std::cyl_bessel_j(0.0, 0.0), std::cyl_bessel_j(0.0, 1.0), std::cyl_bessel_j(1.0, 1.0));
  std::printf("%.4f %.4Lf\n", (double)std::cyl_bessel_jf(0.0f, 1.0f), std::cyl_bessel_jl(1.0L, 1.0L));
  return 0;
}
