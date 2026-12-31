#include <complex>
#include <type_traits>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::is_same_v<std::tuple_element_t<0, std::complex<double>>, double>,
  (int)std::is_same_v<std::tuple_element_t<1, std::complex<float>>, float>); }
