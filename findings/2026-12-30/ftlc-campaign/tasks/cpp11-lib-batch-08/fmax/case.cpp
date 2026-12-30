// numeric/math/fmax — C++11 fmax / fmaxf / fmaxl
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <limits>
static int negzero(double d){uint64_t u;memcpy(&u,&d,8);return (int)(u>>63);}
int main(){
  volatile double qnan=std::numeric_limits<double>::quiet_NaN();
  volatile double nz=-0.0, pz=0.0;
  printf("fmax(1,2)=%.1f fmax(2,1)=%.1f\n",std::fmax(1.0,2.0),std::fmax(2.0,1.0));
  printf("fmax(nan,1)=%.1f fmax(1,nan)=%.1f\n",std::fmax(qnan,1.0),std::fmax(1.0,qnan));
  printf("fmax(nan,nan)=nan:%d\n",(int)std::isnan(std::fmax(qnan,qnan)));
  printf("fmax(-0,0) sign=%d\n",negzero(std::fmax(nz,pz)));
  printf("fmaxf=%d fmaxl=%d\n",(int)(std::fmaxf(1.5f,2.5f)==2.5f),(int)(std::fmaxl(1.5L,2.5L)==2.5L));
  volatile double neg=-5.0;
  printf("mixed-fmax=%d\n",(int)(std::fmax(neg,3.0)==3.0));  // ftlc adds integer/arith mixed overloads
  return 0;
}
