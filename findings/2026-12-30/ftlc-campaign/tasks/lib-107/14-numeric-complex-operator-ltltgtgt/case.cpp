#include <complex>
#include <sstream>
#include <cstdio>
int main(){ std::complex<double> z(3,4); std::ostringstream o; o << z; std::istringstream in(o.str()); std::complex<double> w; in >> w;
  std::printf("%s %.1f %.1f\n", o.str().c_str(), w.real(), w.imag()); }
