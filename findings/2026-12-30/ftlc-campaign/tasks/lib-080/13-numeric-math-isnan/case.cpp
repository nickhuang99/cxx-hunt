// numeric/math/isnan — std::isnan (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("nan=%d qnan=%d snan=%d one=%d inf=%d\n", std::isnan(nan)!=0, std::isnan(std::numeric_limits<double>::quiet_NaN())!=0,
      std::isnan(std::numeric_limits<double>::signaling_NaN())!=0, std::isnan(1.0)!=0, std::isnan(std::numeric_limits<double>::infinity())!=0);
  std::printf("self=%d f=%d l=%d\n", std::isnan(nan*2.0)!=0, std::isnan(std::numeric_limits<float>::quiet_NaN())!=0, std::isnan(std::numeric_limits<long double>::quiet_NaN())!=0);
  return 0;
}
