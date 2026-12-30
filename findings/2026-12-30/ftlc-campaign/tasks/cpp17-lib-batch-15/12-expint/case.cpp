// std::expint / f (C++17, [sf.cmath]) — exponential integral Ei(x)
// why: Ei(x) is the logarithmic integral's kernel (prime counting) and appears in radiative transfer; C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::expint(1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::expint(1.0f)), float>::value, "C++17 float overload must return float");
int main() {
  std::printf("%.6f %.6f %.6f\n", std::expint(1.0), std::expint(0.0), std::expint(-1.0));
  std::printf("%.4f\n", (double)std::expintf(1.0f));
  return 0;
}
