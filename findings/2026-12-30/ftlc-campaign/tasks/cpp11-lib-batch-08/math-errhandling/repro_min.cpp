#include <cmath>
#include <cstdio>
#include <cerrno>
#include <cfenv>
#pragma STDC FENV_ACCESS ON
int main(){
  printf("math_errhandling=%d (MATH_ERRNO=%d MATH_ERREXCEPT=%d)\n",(int)math_errhandling,(int)MATH_ERRNO,(int)MATH_ERREXCEPT);
  volatile double neg=-1.0, zero=0.0, k1000=1000.0;
  errno=0; volatile double a=std::log(neg);
  printf("log(-1): nan=%d errno==EDOM:%d\n",(int)std::isnan(a),(int)(errno==EDOM));
  errno=0; volatile double b=std::exp(k1000);
  printf("exp(1000): inf=%d errno==ERANGE:%d\n",(int)std::isinf(b),(int)(errno==ERANGE));
  errno=0; volatile double c=std::log10(zero);
  printf("log10(0): inf=%d errno==ERANGE:%d\n",(int)std::isinf(c),(int)(errno==ERANGE));
  return 0;
}
