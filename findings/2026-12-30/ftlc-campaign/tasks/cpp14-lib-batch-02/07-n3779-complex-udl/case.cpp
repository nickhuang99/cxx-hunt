#include <complex>
#include <cstdio>

int main() {
    using namespace std::literals;   // <complex> UDLs live in std::literals::complex_literals

    std::complex<double> z1 = 1.0 + 2.0i;
    std::complex<float> zf = 3.0if;         // float literal suffix 'if'
    std::complex<double> z2 = 4.0i * 2.0;   // pure imaginary * real

    std::complex<double> z3 = z1 * z2;      // (1+2i)*(8i) = -16 + 8i
    auto zz = 2.0i;                          // type must be std::complex<double>
    auto zf2 = 1.5if;                        // type must be std::complex<float>

    static_assert(sizeof(zz) == sizeof(std::complex<double>), "double imaginary literal is complex<double>");
    static_assert(sizeof(zf2) == sizeof(std::complex<float>), "float imaginary literal is complex<float>");

    std::printf("z1=%.1f%+.1fi zf=%.1f%+.1fi z2=%.1f%+.1fi z3=%.1f%+.1fi abs=%.3f\n",
                z1.real(), z1.imag(), zf.real(), zf.imag(), z2.real(), z2.imag(),
                z3.real(), z3.imag(), std::abs(z1));
#ifdef __cpp_lib_complex_udls
    std::printf("ftm=%ldL\n", (long)__cpp_lib_complex_udls);
#else
    std::printf("ftm=absent\n");
#endif
    return 0;
}
