// std::complex<T>::operator= (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/operator=.html
#include <complex>
#include <cstdio>
int main(){ std::complex<double> c(1, 2); c = 5.0; double r = c.real(); c = std::complex<double>(2, 3);
  printf("%.1f %.1f\n", r, c.imag()); return 0; }
