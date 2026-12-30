// DUPLICATE of lib-084/12-numeric-complex-atan (same page 'numeric/complex/atan', re-run in this batch)
// numeric/complex/atan — std::atan(complex) (C++11 [complex.transcendentals])
#include <complex>
#include <cstdio>
int main(){
  std::complex<double> z(0.5, 0.0);
  std::complex<double> r=std::atan(z);
  std::printf("roundtrip=%d\n", std::abs(std::tan(r)-z)<1e-12);
  std::complex<double> w(0.5, 0.5);
  std::printf("pair=%d\n", std::abs(std::tan(std::atan(w))-w)<1e-12);
  std::printf("atan0=%d\n", std::abs(std::atan(std::complex<double>(0.0,0.0)))<1e-12);
  return 0;
}
