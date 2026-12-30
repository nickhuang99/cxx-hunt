// numeric/math/fabs — C++11 abs(float/double/long double) + fabs family
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <limits>
static uint64_t b(double d){uint64_t u;memcpy(&u,&d,8);return u;}
int main(){
  volatile double nd=-3.5, nz=-0.0, inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  printf("fabs-3.5=%d\n",(int)(std::fabs(nd)==3.5));
  printf("abs-float=%d\n",(int)(std::abs(-2.5f)==2.5f));
  printf("abs-double=%d\n",(int)(std::abs(-4.25)==4.25));
  printf("abs-longdouble=%d\n",(int)(std::abs(-1.5L)==1.5L));
  printf("fabs-f=%d fabs-l=%d\n",(int)(std::fabs(-1.25f)==1.25f),(int)(std::fabs(-7.5L)==7.5L));
  printf("neg-zero-cleared=%d\n",(int)(b(std::fabs(nz))==0));
  printf("inf=%d nan=%d\n",(int)(std::fabs(inf)==inf),(int)std::isnan(std::fabs(nan)));
  printf("int-abs=%d ll-abs=%d\n",std::abs(-5),std::abs(-6LL));
  return 0;
}
