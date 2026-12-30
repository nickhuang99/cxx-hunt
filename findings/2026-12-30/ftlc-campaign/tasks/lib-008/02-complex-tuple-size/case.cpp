#include <complex>
#include <cstdio>
int main(){ printf("%zu\n", (size_t)std::tuple_size_v<std::complex<double>>); }
