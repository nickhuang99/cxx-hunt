// numeric/fenv/feenv — fegetenv / fesetenv (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  std::feclearexcept(FE_ALL_EXCEPT);
  fenv_t env; std::fegetenv(&env);
  std::feraiseexcept(FE_INVALID); std::fesetround(FE_UPWARD);
  std::fesetenv(&env);
  std::printf("flags_restored=%d round_restored=%d\n", (int)(std::fetestexcept(FE_ALL_EXCEPT)==0), (int)(std::fegetround()==FE_TONEAREST));
  int r=std::fesetenv(FE_DFL_ENV);
  std::printf("dfl=%d\n", r);
  return 0;
}
