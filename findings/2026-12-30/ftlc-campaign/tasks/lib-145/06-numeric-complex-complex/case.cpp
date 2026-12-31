#include <complex>
#include <cstdio>
int main() {
    std::complex<double> a = 2.0;
    std::complex<double> b(3.0, -1.0);
    std::complex<double> c = a + b;
    std::printf("%.1f %.1f\n", c.real(), c.imag());
    return 0;
}
