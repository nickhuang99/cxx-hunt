// numeric/math/isfinite — std::isfinite (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN(), den=std::numeric_limits<double>::denorm_min();
  std::printf("n=%d z=%d d=%d inf=%d nan=%d\n", std::isfinite(1.0)!=0, std::isfinite(0.0)!=0, std::isfinite(den)!=0, std::isfinite(inf)!=0, std::isfinite(nan)!=0);
  std::printf("f=%d l=%d\n", std::isfinite(1.0f)!=0, std::isfinite(1.0L)!=0);
  std::printf("int=%d\n", std::isfinite(42)!=0);
  return 0;
}
