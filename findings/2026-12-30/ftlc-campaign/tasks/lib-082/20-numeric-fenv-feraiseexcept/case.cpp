// numeric/fenv/feraiseexcept — std::feraiseexcept (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  std::feclearexcept(FE_ALL_EXCEPT);
  std::feraiseexcept(FE_OVERFLOW);
  std::printf("ovf=%d inv=%d\n", (int)(std::fetestexcept(FE_OVERFLOW)!=0), (int)(std::fetestexcept(FE_INVALID)!=0));
  std::feraiseexcept(FE_INEXACT);
  std::printf("inex=%d\n", (int)(std::fetestexcept(FE_INEXACT)!=0));
  std::feclearexcept(FE_ALL_EXCEPT);
  return 0;
}
