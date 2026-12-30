#include <complex>
#include <tuple>
#include <cstdio>
int main(){
  std::complex<double> c(1.5, -2.5);
  auto [r, i] = c;                              // structured binding via tuple protocol
  printf("%.1f %.1f\n", r, i);
  std::get<0>(c) = 4.0;                         // get<I> returns a reference
  std::get<1>(c) = 5.0;
  printf("%.1f %.1f %zu\n", c.real(), c.imag(), std::tuple_size<std::complex<double>>::value);
  // tuple converting constructor from a tuple-like (P2165R4 + P2819R2)
  std::complex<double> c2(7.0, 8.0);
  std::tuple<double, double> t = c2;
  printf("%.1f %.1f\n", std::get<0>(t), std::get<1>(t));
}
