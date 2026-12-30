// numeric/fenv/fetestexcept — std::fetestexcept masks (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  std::feclearexcept(FE_ALL_EXCEPT);
  int r=std::feraiseexcept(FE_INVALID);
  std::printf("raise_ret=%d invalid=%d divzero=%d\n", r, (std::fetestexcept(FE_INVALID)!=0), (std::fetestexcept(FE_DIVBYZERO)!=0));
  std::printf("masked=%d any=%d\n", (int)(std::fetestexcept(FE_INVALID|FE_OVERFLOW)!=0), (int)(std::fetestexcept(FE_ALL_EXCEPT)!=0));
  std::feclearexcept(FE_ALL_EXCEPT);
  return 0;
}
