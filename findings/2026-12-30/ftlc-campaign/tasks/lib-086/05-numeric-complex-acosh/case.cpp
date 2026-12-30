// DUPLICATE of lib-084/14-numeric-complex-acosh (same page 'numeric/complex/acosh', re-run in this batch)
// numeric/complex/acosh — std::acosh(complex) (C++11 [complex.transcendentals])
#include <complex>
#include <cstdio>
int main(){
  std::complex<double> z(2.0, 0.5);
  std::complex<double> r=std::acosh(z);
  std::printf("roundtrip=%d\n", std::abs(std::cosh(r)-z)<1e-12);
  std::complex<double> w(0.5, 0.5);
  std::printf("pair=%d\n", std::abs(std::cosh(std::acosh(w))-w)<1e-12);
  std::printf("one=%d\n", std::abs(std::acosh(std::complex<double>(1.0,0.0)))<1e-12);
  return 0;
}
