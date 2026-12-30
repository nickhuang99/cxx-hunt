#include <cfenv>
#include <cstdio>
#pragma STDC FENV_ACCESS ON
int main(){
  std::feclearexcept(FE_ALL_EXCEPT);
  volatile double x = 1e308;
  volatile double y = x + x;   // runtime op, must raise FE_OVERFLOW
  std::printf("rt-overflow=%d\n", std::fetestexcept(FE_OVERFLOW)!=0);
  // constant folding form (issue #725)
  std::feclearexcept(FE_ALL_EXCEPT);
  volatile double z = 1e308 + 1e308;
  std::printf("folded-overflow=%d z>1e308=%d\n", std::fetestexcept(FE_OVERFLOW)!=0, z > 1e308);
  // rounding-sensitive division
  std::fesetround(FE_DOWNWARD);
  volatile double a = 1.0, b = 3.0;
  double q = a / b;
  std::printf("down-q=%.17g\n", q);
  std::fesetround(FE_TONEAREST);
  return 0;
}
