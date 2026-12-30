// std::proj(std::complex) (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/proj.html
#include <complex>
#include <cstdio>
int main(){ auto z = std::proj(std::complex<double>(3, 4)); printf("%.1f %.1f\n", z.real(), z.imag()); return 0; }
