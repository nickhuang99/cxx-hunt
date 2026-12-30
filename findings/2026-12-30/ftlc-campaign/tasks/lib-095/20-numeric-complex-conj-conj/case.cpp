#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z(1.5, -2.0);
    std::complex<double> c = std::conj(z);
    std::printf("re=%.1f im=%.1f\n", c.real(), c.imag());
    return 0;
}
