#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z(0.5, 0.25);
    std::complex<double> r = std::atanh(z);
    std::printf("re=%.12f im=%.12f\\n", r.real(), r.imag());
    return 0;
}
