#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z(0.5, 0.0);
    std::complex<double> r = std::atanh(z);
    std::printf("%.4f %.4f\n", r.real(), std::abs(r.imag()) < 1e-12 ? 0.0 : r.imag());
    return 0;
}
