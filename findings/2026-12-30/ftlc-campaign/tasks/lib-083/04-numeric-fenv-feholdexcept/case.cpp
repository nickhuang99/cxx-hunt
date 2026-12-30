// numeric/fenv/feholdexcept — feholdexcept saves env and disables exceptions (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  std::feclearexcept(FE_ALL_EXCEPT);
  std::feraiseexcept(FE_DIVBYZERO);
  fenv_t env;
  int r=std::feholdexcept(&env);
  std::printf("r=%d flags_now=%d\n", r, (int)(std::fetestexcept(FE_ALL_EXCEPT)==0));
  std::feraiseexcept(FE_OVERFLOW);
  std::printf("raised=%d\n", (int)(std::fetestexcept(FE_OVERFLOW)!=0));
  std::feupdateenv(&env);
  std::printf("after_update=%d\n", (int)(std::fetestexcept(FE_OVERFLOW)!=0));
  std::feclearexcept(FE_ALL_EXCEPT);
  return 0;
}
