// DUPLICATE of lib-080/05-numeric-math-scalbn (same page 'numeric/math/scalbn', re-run in this batch)
// numeric/math/scalbn — std::scalbn/scalbln = x * FLT_RADIX^n (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  std::printf("a=%d b=%d c=%d\n", std::scalbn(1.0,4)==16.0, std::scalbn(1.0,-1)==0.5, std::scalbn(0.0,5)==0.0);
  std::printf("f=%d l=%d\n", std::scalbnf(1.0f,10)==1024.0f, std::scalbnl(1.0L,10)==1024.0L);
  std::printf("bln=%d blnf=%d blnl=%d\n", std::scalbln(1.0,5)==32.0, std::scalblnf(1.0f,5)==32.0f, std::scalblnl(1.0L,5)==32.0L);
  std::printf("big-n=%d\n", (int)std::isinf(std::scalbn(1.0,5000)));
  volatile double nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("nan=%d\n", (int)std::isnan(std::scalbn(nan,1)));
  return 0;
}
