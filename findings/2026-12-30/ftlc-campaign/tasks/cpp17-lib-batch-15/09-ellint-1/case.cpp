// std::ellint_1 / f (C++17, [sf.cmath]) — incomplete elliptic integral of the first kind F(k, phi)
// why: F(k,phi) is the inverse of the Jacobi elliptic function sn; standardized in <cmath> by P0226R1.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::ellint_1(0.5, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::ellint_1(0.5f, 1.0f)), float>::value, "C++17 float overload must return float");
int main() {
  const double pi = 3.14159265358979323846;
  std::printf("%.6f %.6f %.6f\n", std::ellint_1(0.0, pi / 2), std::ellint_1(0.7, 0.0), std::ellint_1(0.5, pi / 2));
  std::printf("%.4f\n", (double)std::ellint_1f(0.5f, (float)(pi / 2)));
  return 0;
}
