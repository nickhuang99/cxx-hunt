#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z(0.5, 0.25);
    std::complex<double> t = std::tanh(z);
    std::printf("re=%.6f im=%.6f\n", t.real(), t.imag());
    return 0;
}
