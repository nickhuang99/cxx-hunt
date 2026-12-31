#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z = std::proj(std::complex<double>(3.0, 4.0));
    std::printf("%.1f %.1f\n", z.real(), z.imag());
    return 0;
}
