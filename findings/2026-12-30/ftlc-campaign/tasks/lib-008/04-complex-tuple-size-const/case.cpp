#include <complex>
#include <cstdio>
int main(){ const std::complex<float> z(1,2);
  printf("%zu\n", (size_t)std::tuple_size<decltype(z)>::value); }
