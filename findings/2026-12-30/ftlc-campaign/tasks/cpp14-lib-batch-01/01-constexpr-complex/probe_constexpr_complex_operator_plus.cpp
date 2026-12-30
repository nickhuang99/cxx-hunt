#include <complex>
#include <cstdio>
constexpr std::complex<double> a(1.0,2.0), b(3.0,4.0);
constexpr std::complex<double> s = a + b;
int main(){ std::printf("%.1f\n", s.real()); }
