// std::hermite / f (C++17, [sf.cmath]) — physicist's Hermite polynomial H_n(x)
// why: H_n(x) are the eigenstates of the quantum harmonic oscillator; P0226R1 makes them standard C++17.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::hermite(0, 1.0)), double>::value, "");
static_assert(std::is_same<decltype(std::hermite(0, 1.0f)), float>::value, "");
static_assert(std::is_same<decltype(std::hermite(3, 0.5f)), float>::value, "C++17 float overload must return float");
int main() {
  std::printf("%.6f %.6f %.6f\n", std::hermite(0, 10.0), std::hermite(3, 10.0), std::hermite(4, 10.0));
  std::printf("%.4f %.6f\n", (double)std::hermitef(3, 10.0f), std::hermite(2, 0.5));
  return 0;
}
