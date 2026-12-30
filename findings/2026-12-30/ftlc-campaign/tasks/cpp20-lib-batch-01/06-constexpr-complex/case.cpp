#include <complex>
#include <cstdio>
constexpr double op() {
  std::complex<double> z(1.0, 2.0);
  auto g = std::conj(z);   // constexpr since C++20 (P0415R1)
  auto n = std::norm(z);   // constexpr since C++20 (P0415R1)
  return g.real() + g.imag() + n;
}
int main() {
  constexpr double v = op();
  double r = op();
  printf("v=%.6f runtime=%.6f\n", v, r);
  return 0;
}
