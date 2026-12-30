// numeric/math/isgreaterequal — std::isgreaterequal (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("t=%d eq=%d f=%d\n", std::isgreaterequal(2.0,1.0)!=0, std::isgreaterequal(1.0,1.0)!=0, std::isgreaterequal(1.0,2.0)!=0);
  std::printf("nan=%d %d\n", std::isgreaterequal(nan,1.0)!=0, std::isgreaterequal(1.0,nan)!=0);
  std::printf("f=%d l=%d\n", std::isgreaterequal(1.0f,1.0f)!=0, std::isgreaterequal(1.0L,2.0L)!=0);
  return 0;
}
