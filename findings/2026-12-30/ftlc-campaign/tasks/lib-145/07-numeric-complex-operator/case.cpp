#include <complex>
#include <cstdio>
int main() {
    std::complex<double> a(1.0, 2.0);
    a = 5.0;
    std::printf("%.1f %.1f\n", a.real(), a.imag());
    a = std::complex<double>(7.0, 8.0);
    std::printf("%.1f %.1f\n", a.real(), a.imag());
    return 0;
}
