// std::atanh(std::complex) (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/atanh.html
#include <complex>
#include <cstdio>
int main(){ auto z = std::atanh(std::complex<double>(0.5, 0.0)); printf("%.4f %.4f\n", z.real(), z.imag()); return 0; }
