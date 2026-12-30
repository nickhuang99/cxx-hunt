// std::complex (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex.html
#include <complex>
#include <cstdio>
int main(){ std::complex<double> a(1,2), b(3,-1); auto c = a + b;
  printf("%.1f %.1f %.2f\n", c.real(), c.imag(), std::abs(a)); return 0; }
