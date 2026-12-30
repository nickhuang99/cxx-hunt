#include <complex>
#include <cstdio>
int main(){
  constexpr double a = std::abs(std::complex<double>(3.0, 4.0));
  std::printf("%.0f\n", a);
}
