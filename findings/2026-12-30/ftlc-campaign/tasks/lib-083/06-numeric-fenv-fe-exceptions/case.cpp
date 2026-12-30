// numeric/fenv/FE exceptions — FE_DIVBYZERO/FE_INEXACT/FE_INVALID/FE_OVERFLOW/FE_UNDERFLOW/FE_ALL_EXCEPT macros
#include <cfenv>
#include <cstdio>
int main(){
  int all=FE_DIVBYZERO|FE_INEXACT|FE_INVALID|FE_OVERFLOW|FE_UNDERFLOW;
  std::printf("pos=%d distinct=%d all=%d\n", (int)(all!=0), (int)(FE_DIVBYZERO!=FE_INEXACT && FE_INVALID!=FE_OVERFLOW && FE_OVERFLOW!=FE_UNDERFLOW), (int)(FE_ALL_EXCEPT==all));
  std::feclearexcept(FE_ALL_EXCEPT);
  std::feraiseexcept(FE_DIVBYZERO|FE_INEXACT);
  int f=std::fetestexcept(FE_DIVBYZERO|FE_INEXACT);
  std::printf("both=%d\n", (int)(f==(FE_DIVBYZERO|FE_INEXACT)));
  std::feclearexcept(FE_ALL_EXCEPT);
  return 0;
}
