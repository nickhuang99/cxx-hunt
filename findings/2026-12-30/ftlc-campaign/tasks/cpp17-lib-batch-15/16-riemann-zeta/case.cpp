// std::riemann_zeta / f (C++17, [sf.cmath]) — Riemann zeta function zeta(s)
// why: zeta(s) governs the distribution of primes and normalization of statistical sums; standardized C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::riemann_zeta(2.0)), double>::value, "");
static_assert(std::is_same<decltype(std::riemann_zeta(2.0f)), float>::value, "C++17 float overload must return float");
int main() {
  std::printf("%.6f %.6f %.6f %.6f\n", std::riemann_zeta(0.0), std::riemann_zeta(2.0), std::riemann_zeta(-1.0), std::riemann_zeta(0.5));
  std::printf("%.4f\n", (double)std::riemann_zetaf(2.0f));
  return 0;
}
