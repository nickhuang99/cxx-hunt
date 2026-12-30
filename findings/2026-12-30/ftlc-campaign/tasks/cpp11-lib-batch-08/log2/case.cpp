// numeric/math/log2 — C++11 log2 / log2f / log2l
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  printf("log2(1024)=%d log2(1)=%d log2(.5)=%d\n",(int)(std::log2(1024.0)==10.0),(int)(std::log2(1.0)==0.0),(int)(std::log2(0.5)==-1.0));
  printf("log2f=%d log2l=%d\n",(int)(std::log2f(8.0f)==3.0f),(int)(std::log2l(8.0L)==3.0L));
  printf("log2(3)=%d\n",(int)(std::fabs(std::log2(3.0)-1.5849625007211562)<1e-15));
  volatile double zero=0.0, nz=-0.0, neg=-1.0, inf=std::numeric_limits<double>::infinity();
  printf("log2(0)=-inf:%d log2(-0)=-inf:%d log2(-1)=nan:%d log2(inf)=inf:%d\n",
    (int)(std::log2(zero)==-inf),(int)(std::log2(nz)==-inf),(int)std::isnan(std::log2(neg)),(int)(std::log2(inf)==inf));
  return 0;
}
