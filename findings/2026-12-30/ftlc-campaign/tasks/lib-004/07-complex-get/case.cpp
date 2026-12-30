#include <complex>
#include <cstdio>
int main(){ std::complex<double> z(3.0, 4.0);
  printf("%.1f %.1f %.1f\n", std::get<0>(z), std::get<1>(z), std::get<std::complex<double>>(z).real()); }
