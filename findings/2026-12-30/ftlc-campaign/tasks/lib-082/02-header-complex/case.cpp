// header/complex — <complex>: complex literal ops, abs/arg/norm/conj, real()/imag() (C++11)
#include <complex>
#include <cstdio>
int main(){
  std::complex<double> a(3.0,4.0), b(1.0,-1.0);
  std::complex<double> c=a*b;
  std::printf("c=%g,%g abs=%g norm=%g\n", c.real(), c.imag(), std::abs(a), std::norm(a));
  std::printf("conj=%g arg=%d\n", std::conj(a).imag(), (int)(std::arg(a)>0.9&&std::arg(a)<0.94));
  std::complex<float> f(1.0f,2.0f); std::printf("f=%g,%g\n", (double)f.real(), (double)f.imag());
  return 0;
}
