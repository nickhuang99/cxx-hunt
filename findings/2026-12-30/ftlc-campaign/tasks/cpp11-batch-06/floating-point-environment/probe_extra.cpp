#include <cfenv>
#include <cstdio>
#include <cmath>
#pragma STDC FENV_ACCESS ON
int main(){
  std::fexcept_t fl;
  std::fenv_t env;
  std::feclearexcept(FE_ALL_EXCEPT);
  std::fesetexceptflag(&fl, FE_ALL_EXCEPT);
  std::printf("setexceptflag-ok=1\n");
  std::feholdexcept(&env);
  volatile double one=1.0, zero=0.0; volatile double q=one/zero;
  std::printf("held-flag=%d\n", (std::fetestexcept(FE_DIVBYZERO)!=0));
  std::feupdateenv(&env);
  std::printf("updated-flag=%d\n", (std::fetestexcept(FE_DIVBYZERO)!=0));
  std::feclearexcept(FE_ALL_EXCEPT);
  std::fegetexceptflag(&fl, FE_ALL_EXCEPT);
  std::fesetexceptflag(&fl, FE_ALL_EXCEPT);
  std::printf("round-modes %d %d %d\n", FE_TONEAREST, FE_DOWNWARD, FE_UPWARD);
  std::fesetround(FE_UPWARD);
  std::printf("up=%d\n", std::fegetround()==FE_UPWARD);
  std::fesetround(FE_DOWNWARD);
  std::printf("down=%d\n", std::fegetround()==FE_DOWNWARD);
  std::fesetround(FE_TOWARDZERO);
  std::printf("zero=%d\n", std::fegetround()==FE_TOWARDZERO);
  std::fesetround(FE_TONEAREST);
  // FE_DFL_ENV restore
  std::fegetenv(&env);
  std::feraiseexcept(FE_INEXACT);
  std::fesetenv(FE_DFL_ENV);
  std::printf("dfl-clears=%d\n", std::fetestexcept(FE_ALL_EXCEPT)==0);
  (void)q;
  return 0;
}
