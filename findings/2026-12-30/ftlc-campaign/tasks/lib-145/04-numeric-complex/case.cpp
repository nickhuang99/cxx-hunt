#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z(3.0, 4.0);
    std::printf("abs=%.1f real=%.1f imag=%.1f\n", std::abs(z), z.real(), z.imag());
    return 0;
}
