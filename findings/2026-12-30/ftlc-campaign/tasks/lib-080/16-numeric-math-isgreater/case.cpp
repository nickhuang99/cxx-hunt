// numeric/math/isgreater — std::isgreater (C++11 [c.math]) quiet comparison, NaN -> false
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("t=%d f=%d eq=%d\n", std::isgreater(2.0,1.0)!=0, std::isgreater(1.0,2.0)!=0, std::isgreater(1.0,1.0)!=0);
  std::printf("nan=%d %d\n", std::isgreater(nan,1.0)!=0, std::isgreater(1.0,nan)!=0);
  std::printf("f=%d l=%d\n", std::isgreater(2.0f,1.0f)!=0, std::isgreater(2.0L,1.0L)!=0);
  return 0;
}
