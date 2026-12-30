// numeric/math/expm1 — C++11 expm1 / expm1f / expm1l (accurate near 0)
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double t=1e-10;
  printf("expm1-1e-10-nonzero=%d\n",(int)(std::expm1(t)!=0.0));
  printf("expm1-0=%d expm1-neg0-sign=%d\n",(int)(std::expm1(0.0)==0.0),(int)std::signbit(std::expm1(-0.0)));
  printf("expm1(1)=%d expm1(-1)=%d\n",(int)(std::fabs(std::expm1(1.0)-1.718281828459045)<1e-15),(int)(std::fabs(std::expm1(-1.0)+0.6321205588285577)<1e-15));
  printf("expm1f=%d expm1l=%d\n",(int)(std::fabs(std::expm1f(0.0f))==0.0f),(int)(std::expm1l(0.0L)==0.0L));
  volatile double inf=std::numeric_limits<double>::infinity(), qnan=std::numeric_limits<double>::quiet_NaN();
  printf("expm1-inf=%d expm1-neg-inf=-1:%d expm1-nan=%d\n",(int)(std::expm1(inf)==inf),(int)(std::expm1(-inf)==-1.0),(int)std::isnan(std::expm1(qnan)));
  return 0;
}
