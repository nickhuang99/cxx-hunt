// numeric/fenv/feclearexcept — std::feclearexcept / fetestexcept / feraiseexcept (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  std::feclearexcept(FE_ALL_EXCEPT);
  std::printf("clear=%d\n", (int)(std::fetestexcept(FE_ALL_EXCEPT)==0));
  volatile double z=0.0; volatile double r=1.0/z; (void)r;
  int raised=std::fetestexcept(FE_DIVBYZERO)!=0;
  std::feclearexcept(FE_ALL_EXCEPT);
  std::printf("raised=%d afterclear=%d\n", raised, (int)std::fetestexcept(FE_DIVBYZERO)==0);
  return 0;
}
