// numeric/fenv/feexceptflag — fegetexceptflag / fesetexceptflag (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  std::feclearexcept(FE_ALL_EXCEPT);
  std::feraiseexcept(FE_OVERFLOW);
  fexcept_t f;
  int r=std::fegetexceptflag(&f, FE_OVERFLOW);
  std::feclearexcept(FE_ALL_EXCEPT);
  int s=std::fesetexceptflag(&f, FE_OVERFLOW);
  std::printf("get=%d set=%d ovf=%d inv=%d\n", r, s, (int)(std::fetestexcept(FE_OVERFLOW)!=0), (int)(std::fetestexcept(FE_INVALID)!=0));
  std::feclearexcept(FE_ALL_EXCEPT);
  return 0;
}
