// DUPLICATE of lib-079/20-numeric-math-nearbyint (same page 'numeric/math/nearbyint', re-run in this batch)
// numeric/math/nearbyint — std::nearbyint/rint rounding to nearest-even in default FE_TONEAREST (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("a=%d b=%d c=%d\n", std::nearbyint(2.3)==2.0, std::nearbyint(2.7)==3.0, std::nearbyint(-2.7)==-3.0);
  std::printf("tie_even=%d %d\n", std::nearbyint(2.5)==2.0, std::nearbyint(3.5)==4.0);
  std::printf("f=%d l=%d inf=%d nan=%d\n", std::nearbyintf(2.7f)==3.0f, std::nearbyintl(-2.7L)==-3.0L, std::nearbyint(inf)==inf, std::isnan(std::nearbyint(nan)));
  std::printf("tie_neg=%d\n", std::nearbyint(-2.5)==-2.0);
  return 0;
}
