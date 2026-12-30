// std::laguerre / f (C++17, [sf.cmath]) — Laguerre polynomial L_n(x)
// why: L_n are the radial eigenfunctions of the hydrogen atom; P0226R1 makes them standard in <cmath>.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::laguerre(0, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::laguerre(0, 1.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::laguerre(2, 0.5f)), float>::value, "C++17 float overload must return float");
int main() {
  std::printf("%.6f %.6f %.6f\n", std::laguerre(1, 0.5), std::laguerre(2, 0.5), std::laguerre(3, 0.0));
  std::printf("%.4f\n", (double)std::laguerref(2, 0.5f));
  return 0;
}
