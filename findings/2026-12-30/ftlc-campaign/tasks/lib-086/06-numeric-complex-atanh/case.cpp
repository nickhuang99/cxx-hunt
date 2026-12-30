// DUPLICATE of lib-084/15-numeric-complex-atanh (same page 'numeric/complex/atanh', re-run in this batch)
// numeric/complex/atanh — std::atanh(complex) (C++11 [complex.transcendentals])
#include <complex>
#include <cstdio>
int main(){
  std::complex<double> z(0.5, 0.25);
  std::complex<double> r=std::atanh(z);
  std::printf("roundtrip=%d\n", std::abs(std::tanh(r)-z)<1e-12);
  std::printf("zero=%d\n", std::abs(std::atanh(std::complex<double>(0.0,0.0)))<1e-12);
  std::complex<double> w(0.9, 0.0);
  std::printf("real=%d\n", std::abs(std::tanh(std::atanh(w))-w)<1e-12);
  return 0;
}
