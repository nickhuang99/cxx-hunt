// std::comp_ellint_1 / f (C++17, [sf.cmath]) — complete elliptic integral of the first kind K(k)
// why: K(k) is the quarter-period of a pendulum and of the Jacobi elliptic functions; C++17 makes it standard.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::comp_ellint_1(0.5)), double>::value, "");
static_assert(std::is_same<decltype(std::comp_ellint_1(0.5f)), float>::value, "C++17 float overload must return float");
int main() {
  const double pi = 3.14159265358979323846;
  std::printf("%.6f %.6f %.6f\n", std::comp_ellint_1(0.0), pi / 2, std::comp_ellint_1(0.5));
  std::printf("%.4f %.4f\n", (double)std::comp_ellint_1f(0.5f), (double)std::comp_ellint_1f(0.0f));
  return 0;
}
