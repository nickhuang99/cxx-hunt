#include <complex>
#include <cstdio>
int main(){ std::complex<double> z(1,2); z *= 2.0; printf("%.1f %.1f\n", z.real(), z.imag()); }
