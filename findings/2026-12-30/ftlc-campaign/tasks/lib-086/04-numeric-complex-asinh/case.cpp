// DUPLICATE of lib-084/13-numeric-complex-asinh (same page 'numeric/complex/asinh', re-run in this batch)
// numeric/complex/asinh — std::asinh(complex) (C++11 [complex.transcendentals])
#include <complex>
#include <cstdio>
int main(){
  std::complex<double> z(0.5, 0.5);
  std::complex<double> r=std::asinh(z);
  std::printf("roundtrip=%d\n", std::abs(std::sinh(r)-z)<1e-12);
  std::printf("asinh0=%d\n", std::abs(std::asinh(std::complex<double>(0.0,0.0)))<1e-12);
  std::complex<double> w(-2.0, 1.0);
  std::printf("neg=%d\n", std::abs(std::sinh(std::asinh(w))-w)<1e-12);
  return 0;
}
