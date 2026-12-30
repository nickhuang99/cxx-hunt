// DUPLICATE of lib-084/11-numeric-complex-acos (same page 'numeric/complex/acos', re-run in this batch)
// numeric/complex/acos — std::acos(complex) (C++11 [complex.transcendentals])
#include <complex>
#include <cstdio>
int main(){
  std::complex<double> z(0.5, 0.0);
  std::complex<double> r=std::acos(z);
  std::printf("eq=%d\n", std::abs(std::cos(r)-z)<1e-12);
  std::complex<double> w(0.5, 0.5);
  std::printf("pair=%d\n", std::abs(std::cos(std::acos(w))-w)<1e-12);
  std::printf("acos1=%d\n", std::abs(std::acos(std::complex<double>(1.0,0.0)))<1e-12);
  return 0;
}
