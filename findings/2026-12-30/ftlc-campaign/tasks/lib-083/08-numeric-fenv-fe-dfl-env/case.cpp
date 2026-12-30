// numeric/fenv/FE DFL ENV — FE_DFL_ENV macro usable with fesetenv/feupdateenv (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  std::fesetround(FE_UPWARD);
  std::feraiseexcept(FE_INVALID);
  int r=std::fesetenv(FE_DFL_ENV);
  std::printf("r=%d tonear=%d flags=%d\n", r, (int)(std::fegetround()==FE_TONEAREST), (int)(std::fetestexcept(FE_INVALID)==0));
  int r2=std::feupdateenv(FE_DFL_ENV);
  std::printf("upd=%d\n", r2);
  return 0;
}
