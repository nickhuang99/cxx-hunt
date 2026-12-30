// DUPLICATE of lib-079/19-numeric-math-trunc (same page 'numeric/math/trunc', re-run in this batch)
// numeric/math/trunc — std::trunc/truncf/truncl toward zero (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("a=%d b=%d c=%d d=%d\n", std::trunc(2.7)==2.0, std::trunc(-2.7)==-2.0, std::trunc(2.0)==2.0, std::trunc(-0.5)==0.0);
  std::printf("negzero=%d\n", (int)std::signbit(std::trunc(-0.5)));
  std::printf("f=%d l=%d inf=%d nan=%d\n", std::truncf(-1.9f)==-1.0f, std::truncl(1.9L)==1.0L, std::trunc(inf)==inf, std::isnan(std::trunc(nan)));
  std::printf("int=%d\n", std::trunc(5)==5.0);
  return 0;
}
