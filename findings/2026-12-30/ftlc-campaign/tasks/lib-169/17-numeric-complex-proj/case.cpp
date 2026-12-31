#include <complex>
#include <limits>
#include <cstdio>
int main() {
    std::complex<double> z(1.0, 2.0);
    std::complex<double> p = std::proj(z);
    std::complex<double> inf(std::numeric_limits<double>::infinity(), 0.0);
    std::complex<double> pi = std::proj(inf);
    std::printf("re=%.12f im=%.12f inf_re=%.12f inf_im=%.12f\n", p.real(), p.imag(), pi.real(), pi.imag());
    return 0;
}
