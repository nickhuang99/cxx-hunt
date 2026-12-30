// DUPLICATE of lib-084/10-numeric-complex-asin (same page 'numeric/complex/asin', re-run in this batch)
// numeric/complex/asin — std::asin(complex) (C++11 [complex.transcendentals])
#include <complex>
#include <cstdio>
int main(){
  std::complex<double> z(0.5, 0.0);
  std::complex<double> s=std::sin(std::asin(z));
  std::printf("roundtrip=%d re=%g im=%g\n", (int)(std::abs(s.real()-0.5)<1e-12 && std::abs(s.imag())<1e-12), z.real(), z.imag());
  std::complex<double> w(0.5, 0.5);
  std::complex<double> a=std::asin(w);
  std::printf("pair=%d\n", std::abs(std::sin(a)-w)<1e-12);
  std::complex<float> f(0.5f,0.0f); std::printf("f=%d\n", std::abs(std::asin(f)-std::asin(std::complex<float>(0.5f,0)))<1e-6f);
  return 0;
}
