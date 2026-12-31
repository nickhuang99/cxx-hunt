#include <complex>
#include <cstdio>
int main() {
    std::complex<double> a(1, 2), b(3, -1);
    std::complex<double> c = a * b;
    printf("%d %d %.1f %.1f\n", (int)(c.real() == 5.0), (int)(c.imag() == 5.0), std::abs(a), std::real(b));
    return 0;
}
