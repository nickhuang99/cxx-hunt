// std::complex<T>::complex (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/complex.html
#include <complex>
#include <cstdio>
int main(){ std::complex<double> a; std::complex<double> b(2.0); std::complex<double> c(1.0, 3.0);
  printf("%.1f %.1f %.1f\n", a.real(), b.real(), c.imag()); return 0; }
