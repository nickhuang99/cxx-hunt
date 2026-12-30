// DUPLICATE of lib-080/07-numeric-math-logb (same page 'numeric/math/logb', re-run in this batch)
// numeric/math/logb — std::logb(x): unbiased exponent as floating value (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  std::printf("8=%g 1=%g 0.5=%g\n", std::logb(8.0), std::logb(1.0), std::logb(0.5));
  std::printf("neg=%g same=%d\n", std::logb(-8.0), std::logb(-8.0)==std::logb(8.0));
  std::printf("f=%g l=%g\n",(double)std::logbf(8.0f),(double)std::logbl(8.0L));
  volatile double z=0.0, nan=std::numeric_limits<double>::quiet_NaN(), inf=std::numeric_limits<double>::infinity();
  std::printf("zero_is_inf=%d nan=%d inf=%d\n", std::isinf(std::logb(z)), std::isnan(std::logb(nan)), std::isinf(std::logb(inf)));
  return 0;
}
