// numeric/math/exp2 — C++11 exp2 / exp2f / exp2l
#include <cmath>
#include <cstdio>
#include <limits>
static int close(double x,double y,double tol){double d=x-y; if(d<0)d=-d; return d<=tol;}
int main(){
  printf("exp2(10)=%d exp2(3)=%d exp2(0)=%d\n",(int)(std::exp2(10.0)==1024.0),(int)(std::exp2(3.0)==8.0),(int)(std::exp2(0.0)==1.0));
  printf("exp2(-1)=%d exp2(.5)=%d\n",(int)(std::exp2(-1.0)==0.5),close(std::exp2(0.5),1.4142135623730951,1e-15));
  printf("exp2f=%d exp2l=%d\n",(int)(std::exp2f(5.0f)==32.0f),(int)(std::exp2l(5.0L)==32.0L));
  printf("minsub=%d\n",(int)(std::exp2(-1074.0)==std::numeric_limits<double>::denorm_min()));
  volatile double inf=std::numeric_limits<double>::infinity(), qnan=std::numeric_limits<double>::quiet_NaN();
  printf("exp2-inf=%d exp2-neg-inf0=%d exp2-nan=%d\n",(int)(std::exp2(inf)==inf),(int)(std::exp2(-inf)==0.0),(int)std::isnan(std::exp2(qnan)));
  volatile double big=2000.0;
  printf("overflow=%d\n",(int)(std::exp2(big)==inf));
  return 0;
}
