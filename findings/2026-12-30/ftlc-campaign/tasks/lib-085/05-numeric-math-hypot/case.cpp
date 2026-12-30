// DUPLICATE of lib-079/01-numeric-math-hypot (same page 'numeric/math/hypot', re-run in this batch)
// numeric/math/hypot — std::hypot(x,y) (C++11 [c.math]) 2-arg; 3-arg is C++17
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("345=%d\n", std::hypot(3.0,4.0)==5.0);
  std::printf("neg=%d\n", std::hypot(-3.0,-4.0)==5.0);
  std::printf("f=%d\n", (int)(std::hypotf(3.0f,4.0f)==5.0f));
  std::printf("l=%d\n", (int)(std::hypotl(3.0L,4.0L)==5.0L));
  std::printf("zero=%d inf=%d nan=%d\n", std::hypot(0.0,0.0)==0.0, std::isinf(std::hypot(inf,1.0)), std::isnan(std::hypot(nan,1.0)));
  std::printf("overflow-safe=%d\n", std::hypot(1e300,1e300) < inf);
  return 0;
}
