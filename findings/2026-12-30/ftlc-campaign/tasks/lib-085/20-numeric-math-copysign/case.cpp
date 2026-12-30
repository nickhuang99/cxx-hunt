// DUPLICATE of lib-080/09-numeric-math-copysign (same page 'numeric/math/copysign', re-run in this batch)
// numeric/math/copysign — std::copysign(mag, sgn) (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  std::printf("a=%g b=%g\n", std::copysign(3.0,-1.0), std::copysign(-3.0,1.0));
  std::printf("zero=%d\n", (int)std::signbit(std::copysign(0.0,-0.0)));
  std::printf("negzero=%d\n", (int)std::signbit(std::copysign(-0.0, 1.0)));
  std::printf("f=%g l=%g\n",(double)std::copysignf(2.0f,-1.0f),(double)std::copysignl(2.0L,-1.0L));
  volatile double nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("nan=%d signed=%g\n", (int)std::isnan(std::copysign(nan,-1.0)), std::copysign(1.0, -0.0));
  return 0;
}
