// std::ellint_3 / f (C++17, [sf.cmath]) — incomplete elliptic integral of the third kind PI(n,k,phi)
// why: PI(n,k,phi) shows up for a spherical pendulum / gravitational potential with a characteristic n; C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::ellint_3(0.5, 0.5, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::ellint_3(0.5f, 0.5f, 1.0f)), float>::value, "C++17 float overload must return float");
int main() {
  const double pi = 3.14159265358979323846;
  std::printf("%.6f %.6f %.6f\n", std::ellint_3(0.0, 0.0, pi / 2), std::ellint_3(0.5, 0.0, pi / 2), std::ellint_3(0.5, 0.5, pi / 2));
  std::printf("%.4f\n", (double)std::ellint_3f(0.5f, 0.5f, (float)(pi / 2)));
  return 0;
}
