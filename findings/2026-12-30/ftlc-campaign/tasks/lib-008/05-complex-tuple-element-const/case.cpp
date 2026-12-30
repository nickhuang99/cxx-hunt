#include <complex>
#include <cstdio>
int main(){ using T = std::tuple_element<1, std::complex<long double>>::type;
  printf("%d\n", (int)std::is_same_v<T, long double>); }
