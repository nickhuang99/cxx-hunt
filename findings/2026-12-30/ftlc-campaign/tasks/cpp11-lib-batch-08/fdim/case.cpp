// numeric/math/fdim — C++11 fdim / fdimf / fdiml (positive difference)
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  printf("fdim(5,3)=%.1f fdim(3,5)=%.1f fdim(4,4)=%.1f\n",std::fdim(5.0,3.0),std::fdim(3.0,5.0),std::fdim(4.0,4.0));
  printf("fdim(-1,-3)=%.1f\n",std::fdim(-1.0,-3.0));
  printf("fdimf=%d fdiml=%d\n",(int)(std::fdimf(5.0f,3.0f)==2.0f),(int)(std::fdiml(5.0L,3.0L)==2.0L));
  volatile double inf=std::numeric_limits<double>::infinity(), qnan=std::numeric_limits<double>::quiet_NaN();
  printf("inf-inf-nan=%d inf-1-inf=%d nan-in=%d\n",(int)std::isnan(std::fdim(inf,inf)),(int)(std::fdim(inf,1.0)==inf),(int)std::isnan(std::fdim(qnan,1.0)));
  return 0;
}
