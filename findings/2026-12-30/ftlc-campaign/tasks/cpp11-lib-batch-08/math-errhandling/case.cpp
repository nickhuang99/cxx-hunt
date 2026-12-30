// numeric/math/math_errhandling — C++11 macros math_errhandling / MATH_ERRNO / MATH_ERREXCEPT
#include <cmath>
#include <cstdio>
#include <cerrno>
#include <cfenv>
#pragma STDC FENV_ACCESS ON
int main(){
  printf("mh=%d\n", (int)math_errhandling);
  printf("errno-bit=%d\n", (int)((math_errhandling & MATH_ERRNO)!=0));
  printf("except-bit=%d\n", (int)((math_errhandling & MATH_ERREXCEPT)!=0));
  printf("consts=%d/%d\n", (int)MATH_ERRNO, (int)MATH_ERREXCEPT);
  volatile double neg=-1.0, zero=0.0, ten=10.0, k1000=1000.0;
  errno=0; feclearexcept(FE_ALL_EXCEPT);
  volatile double a=std::log(neg);
  printf("log(-1): nan=%d errno-edom=%d fe-invalid=%d\n",(int)std::isnan(a),(int)(errno==EDOM),(int)(fetestexcept(FE_INVALID)!=0));
  errno=0; feclearexcept(FE_ALL_EXCEPT);
  volatile double b=std::log(zero);
  printf("log(0): inf=%d errno-erange=%d fe-div0=%d\n",(int)std::isinf(b),(int)(errno==ERANGE),(int)(fetestexcept(FE_DIVBYZERO)!=0));
  errno=0; feclearexcept(FE_ALL_EXCEPT);
  volatile double c=std::log10(zero);
  printf("log10(0): inf=%d errno-erange=%d\n",(int)std::isinf(c),(int)(errno==ERANGE));
  errno=0;
  volatile double d=std::exp(k1000);
  printf("exp(1000): inf=%d errno-erange=%d\n",(int)std::isinf(d),(int)(errno==ERANGE));
  errno=0;
  volatile double e=std::pow(neg,0.5);
  printf("pow(-1,.5): nan=%d errno-edom=%d\n",(int)std::isnan(e),(int)(errno==EDOM));
  printf("dom-check=%d\n",(int)(ten>0));
  return 0;
}
