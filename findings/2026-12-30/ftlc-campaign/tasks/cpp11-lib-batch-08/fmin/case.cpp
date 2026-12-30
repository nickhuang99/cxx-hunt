// numeric/math/fmin — C++11 fmin / fminf / fminl
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <limits>
static int negzero(double d){uint64_t u;memcpy(&u,&d,8);return (int)(u>>63);}
int main(){
  volatile double qnan=std::numeric_limits<double>::quiet_NaN();
  volatile double nz=-0.0, pz=0.0;
  printf("fmin(1,2)=%.1f fmin(2,1)=%.1f\n",std::fmin(1.0,2.0),std::fmin(2.0,1.0));
  printf("fmin(nan,1)=%.1f fmin(1,nan)=%.1f\n",std::fmin(qnan,1.0),std::fmin(1.0,qnan));
  printf("fmin(nan,nan)=nan:%d\n",(int)std::isnan(std::fmin(qnan,qnan)));
  printf("fmin(-0,0) sign=%d\n",negzero(std::fmin(nz,pz)));
  printf("fminf=%d fminl=%d\n",(int)(std::fminf(1.5f,2.5f)==1.5f),(int)(std::fminl(1.5L,2.5L)==1.5L));
  printf("neg-below=%d\n",(int)(std::fmin(-5.0,3.0)==-5.0));
  return 0;
}
