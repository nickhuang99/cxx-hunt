// numeric/math/log1p — C++11 log1p / log1pf / log1pl (accurate near 0)
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double t=1e-10;
  printf("log1p-1e-10-nonzero=%d\n",(int)(std::log1p(t)!=0.0));
  printf("acc=%d naive-loses=%d\n",(int)(std::fabs(std::log1p(t)-1e-10)<1e-16),(int)(std::log(1.0+t)==1.0));
  printf("log1p(0)=0:%d log1p(-0)-sign=%d\n",(int)(std::log1p(0.0)==0.0),(int)std::signbit(std::log1p(-0.0)));
  printf("log1p(1)=%d\n",(int)(std::fabs(std::log1p(1.0)-0.6931471805599453)<1e-15));
  printf("log1pf=%d log1pl=%d\n",(int)(std::log1pf(0.0f)==0.0f),(int)(std::log1pl(0.0L)==0.0L));
  volatile double inf=std::numeric_limits<double>::infinity();
  printf("log1p(-1)=-inf:%d log1p(-2)=nan:%d log1p(inf)=inf:%d\n",(int)(std::log1p(-1.0)==-inf),(int)std::isnan(std::log1p(-2.0)),(int)(std::log1p(inf)==inf));
  return 0;
}
