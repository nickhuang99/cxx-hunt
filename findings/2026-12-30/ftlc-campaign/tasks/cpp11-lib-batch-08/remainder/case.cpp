// numeric/math/remainder — C++11 remainder / remainderf / remainderl (IEEE 60559, ties to even)
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  printf("rem(5,2)=%.1f\n", std::remainder(5.0,2.0));
  printf("rem(2,5)=%.1f\n", std::remainder(2.0,5.0));
  printf("tie-even: (1,2)=%.1f (3,2)=%.1f\n", std::remainder(1.0,2.0), std::remainder(3.0,2.0));
  printf("neg=%d\n",(int)(std::remainder(-5.0,2.0)==-1.0));
  printf("remf=%d reml=%d\n",(int)(std::remainderf(5.0f,2.0f)==1.0f),(int)(std::remainderl(5.0L,2.0L)==1.0L));
  volatile double inf=std::numeric_limits<double>::infinity();
  printf("inf-nan=%d y0-nan=%d\n",(int)std::isnan(std::remainder(inf,2.0)),(int)std::isnan(std::remainder(1.0,0.0)));
  printf("x-inf=%d\n",(int)(std::remainder(3.0,inf)==3.0));
  return 0;
}
