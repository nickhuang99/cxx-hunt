// numeric/math/isunordered — std::isunordered (C++11 [c.math]) true iff an arg is NaN
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("nn=%d n1=%d 1n=%d ord=%d eq=%d\n", std::isunordered(nan,nan)!=0, std::isunordered(nan,1.0)!=0, std::isunordered(1.0,nan)!=0,
      std::isunordered(1.0,2.0)!=0, std::isunordered(1.0,1.0)!=0);
  std::printf("f=%d l=%d\n", std::isunordered(std::numeric_limits<float>::quiet_NaN(),1.0f)!=0, std::isunordered(1.0L,2.0L)!=0);
  return 0;
}
