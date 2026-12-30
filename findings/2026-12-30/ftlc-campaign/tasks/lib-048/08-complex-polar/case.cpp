// std::polar(std::complex) (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/polar.html
#include <complex>
#include <cstdio>
int main(){ auto z = std::polar(2.0, 0.0); printf("%.2f %.2f\n", z.real(), z.imag()); return 0; }
