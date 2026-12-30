// numeric/math/isless — std::isless (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("t=%d f=%d eq=%d\n", std::isless(1.0,2.0)!=0, std::isless(2.0,1.0)!=0, std::isless(1.0,1.0)!=0);
  std::printf("nan=%d %d\n", std::isless(nan,1.0)!=0, std::isless(1.0,nan)!=0);
  std::printf("f=%d l=%d\n", std::isless(1.0f,2.0f)!=0, std::isless(2.0L,1.0L)!=0);
  return 0;
}
