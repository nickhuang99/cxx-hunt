// numeric/complex/proj — std::proj(complex) (C++11 [complex.value.ops])
#include <complex>
#include <cstdio>
#include <limits>
int main(){
  std::complex<double> z(1.0, 2.0);
  std::complex<double> p=std::proj(z);
  std::printf("eq=%d\n", p==z);
  std::complex<double> inf(std::numeric_limits<double>::infinity(), 1.0);
  std::complex<double> pi=std::proj(inf);
  std::printf("inf_re=%d im=%g\n", (int)std::isinf(pi.real()), pi.imag());
  std::complex<float> f(1.0f, -2.0f);
  std::printf("f=%d\n", std::proj(f)==f);
  return 0;
}
