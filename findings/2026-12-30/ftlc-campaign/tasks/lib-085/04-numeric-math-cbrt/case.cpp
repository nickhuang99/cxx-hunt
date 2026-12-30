// DUPLICATE of lib-078/20-numeric-math-cbrt (same page 'numeric/math/cbrt', re-run in this batch)
// numeric/math/cbrt — std::cbrt/cbrtf/cbrtl (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  std::printf("27=%d neg=%d\n", std::fabs(std::cbrt(27.0)-3.0)<1e-12, std::fabs(std::cbrt(-8.0)+2.0)<1e-12);
  std::printf("f=%d l=%d\n", std::fabs(std::cbrtf(27.0f)-3.0f)<1e-5f, std::fabs(std::cbrtl(-27.0L)+3.0L)<1e-15L);
  volatile double nan=std::numeric_limits<double>::quiet_NaN(), inf=std::numeric_limits<double>::infinity();
  std::printf("nan=%d inf=%d zero=%d\n", std::isnan(std::cbrt(nan)), std::cbrt(inf)==inf, std::cbrt(0.0)==0.0);
  return 0;
}
