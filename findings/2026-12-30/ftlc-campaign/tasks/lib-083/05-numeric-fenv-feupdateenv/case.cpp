// numeric/fenv/feupdateenv — feupdateenv restores env then re-raises saved flags (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  std::feclearexcept(FE_ALL_EXCEPT);
  fenv_t env; std::fegetenv(&env);
  std::fesetround(FE_UPWARD);
  std::feraiseexcept(FE_INEXACT);
  int r=std::feupdateenv(&env);
  std::printf("r=%d round=%d inexact=%d\n", r, (int)(std::fegetround()==FE_TONEAREST), (int)(std::fetestexcept(FE_INEXACT)!=0));
  int r2=std::feupdateenv(FE_DFL_ENV);
  std::printf("dfl=%d\n", r2);
  std::feclearexcept(FE_ALL_EXCEPT);
  return 0;
}
