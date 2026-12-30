// numeric/math/islessequal — std::islessequal (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("t=%d eq=%d f=%d\n", std::islessequal(1.0,2.0)!=0, std::islessequal(1.0,1.0)!=0, std::islessequal(2.0,1.0)!=0);
  std::printf("nan=%d %d\n", std::islessequal(nan,1.0)!=0, std::islessequal(1.0,nan)!=0);
  std::printf("f=%d l=%d\n", std::islessequal(1.0f,1.0f)!=0, std::islessequal(2.0L,1.0L)!=0);
  return 0;
}
