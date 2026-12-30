// std::comp_ellint_3 / f (C++17, [sf.cmath]) — complete elliptic integral of the third kind PI(n,k)
// why: PI(n,k) appears in the period of a pendulum with an added torque and in geodesy; made standard in C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::comp_ellint_3(0.5, 0.5)), double>::value, "");
static_assert(std::is_same<decltype(std::comp_ellint_3(0.5f, 0.5f)), float>::value, "C++17 float overload must return float");
int main() {
  const double pi = 3.14159265358979323846;
  std::printf("%.6f %.6f\n", std::comp_ellint_3(0.0, 0.0), pi / 2);
  std::printf("%.6f %.4f\n", std::comp_ellint_3(0.5, 0.5), (double)std::comp_ellint_3f(0.5f, 0.5f));
  return 0;
}
