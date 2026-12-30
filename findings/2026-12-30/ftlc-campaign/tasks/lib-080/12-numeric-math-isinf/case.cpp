// numeric/math/isinf — std::isinf (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("inf=%d ninf=%d one=%d nan=%d zero=%d\n", std::isinf(inf)!=0, std::isinf(-inf)!=0, std::isinf(1.0)!=0, std::isinf(nan)!=0, std::isinf(0.0)!=0);
  std::printf("f=%d l=%d\n", std::isinf(std::numeric_limits<float>::infinity())!=0, std::isinf(std::numeric_limits<long double>::infinity())!=0);
  return 0;
}
