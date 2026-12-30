// DUPLICATE of lib-080/01-numeric-math-rint (same page 'numeric/math/rint', re-run in this batch)
// numeric/math/rint — std::rint family + lrint/llround-style integer returns (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("a=%d b=%d tie=%d %d\n", std::rint(2.3)==2.0, std::rint(2.7)==3.0, std::rint(2.5)==2.0, std::rint(3.5)==4.0);
  std::printf("neg=%d %d\n", std::rint(-2.7)==-3.0, std::rint(-2.5)==-2.0);
  std::printf("f=%d l=%d\n", std::rintf(2.7f)==3.0f, std::rintl(-2.7L)==-3.0L);
  std::printf("lrint=%ld lround=%ld ll=%lld\n", std::lrint(2.7), std::lround(2.5), std::llrint(-2.7));
  std::printf("inf=%d nan=%d\n", std::rint(inf)==inf, std::isnan(std::rint(nan)));
  return 0;
}
