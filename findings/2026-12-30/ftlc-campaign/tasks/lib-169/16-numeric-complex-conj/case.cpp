#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z(1.5, -2.5);
    std::complex<double> c = std::conj(z);
    std::complex<double> r = std::conj(3.0);
    std::printf("re=%.12f im=%.12f rr=%.12f ri=%.12f\n", c.real(), c.imag(), r.real(), r.imag());
    return 0;
}
