#include <complex>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << std::complex<double>(1.5, -2.5);
  std::complex<double> z; std::istringstream is(os.str()); is >> z;
  printf("%.1f %.1f\n", z.real(), z.imag()); }
