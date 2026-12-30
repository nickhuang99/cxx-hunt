// header/cmath — <cmath>: C++11 overloads for float/long double + abs/fmod/sqrt/pow/nan/isnan (C++11)
#include <cmath>
#include <cstdio>
int main(){
  std::printf("sqrt=%d pow=%d fmod=%d\n", std::sqrt(4.0f)==2.0f, std::pow(2.0,10.0)==1024.0, std::fmod(7.5,2.0)==1.5);
  std::printf("abs_over=%d\n", std::abs(-2.5f)==2.5f);
  std::printf("nan=%d isnan=%d\n", (int)std::isnan(std::nan("")), (int)std::isnan(std::sqrt(-1.0)));
  std::printf("fma_like=%d\n", (int)(std::hypot(3.0,4.0)==5.0));
  return 0;
}
