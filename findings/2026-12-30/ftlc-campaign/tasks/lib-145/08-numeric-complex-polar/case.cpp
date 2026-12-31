#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z = std::polar(2.0, 0.0);
    std::printf("%.1f %.1f r=%.1f\n", z.real(), z.imag(), std::abs(z));
    return 0;
}
