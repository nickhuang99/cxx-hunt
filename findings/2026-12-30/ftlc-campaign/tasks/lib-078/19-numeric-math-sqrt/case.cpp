// numeric/math/sqrt — std::sqrt/sqrtf/sqrtl (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  std::printf("4=%d 2=%d neg_nan=%d\n", std::sqrt(4.0)==2.0, (int)(std::sqrt(2.0)>1.4142 && std::sqrt(2.0)<1.4143), (int)std::isnan(std::sqrt(-1.0)));
  std::printf("f=%d l=%d\n", std::sqrtf(9.0f)==3.0f, std::sqrtl(16.0L)==4.0L);
  volatile double inf=std::numeric_limits<double>::infinity();
  std::printf("inf=%d zero=%d negzero=%d\n", std::sqrt(inf)==inf, std::sqrt(0.0)==0.0, (int)std::signbit(std::sqrt(-0.0)));
  std::printf("int=%d\n", std::sqrt(9)==3.0);
  return 0;
}
