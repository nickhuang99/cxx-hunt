// numeric/math/signbit — std::signbit (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double nz=-0.0, nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("neg=%d pos=%d negzero=%d poszero=%d\n", std::signbit(-1.0)!=0, std::signbit(1.0)!=0, std::signbit(nz)!=0, std::signbit(0.0)!=0);
  std::printf("neg_nan=%d\n", std::signbit(-nan)!=0);
  std::printf("f=%d l=%d\n", std::signbit(-1.0f)!=0, std::signbit(-1.0L)!=0);
  std::printf("int=%d\n", std::signbit(-5)!=0);
  return 0;
}
