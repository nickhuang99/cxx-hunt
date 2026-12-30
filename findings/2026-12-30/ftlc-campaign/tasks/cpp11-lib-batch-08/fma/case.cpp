// numeric/math/fma — C++11 fused multiply-add fma / fmaf / fmal
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double a=0.1, b=0.1, c=-0.01;
  double fused=std::fma(a,b,c);
  double unfused=a*b+c;
  printf("fused-nonzero=%d unfused-nonzero=%d differ=%d\n",(int)(fused!=0.0),(int)(unfused!=0.0),(int)(fused!=unfused));
  printf("fma(2,3,4)=%.1f\n", std::fma(2.0,3.0,4.0));
  printf("fmaf=%d fmal=%d\n",(int)(std::fmaf(2.0f,3.0f,4.0f)==10.0f),(int)(std::fmal(2.0L,3.0L,4.0L)==10.0L));
  volatile double inf=std::numeric_limits<double>::infinity(), zero=0.0, qnan=std::numeric_limits<double>::quiet_NaN();
  printf("inf*0+1=nan:%d\n",(int)std::isnan(std::fma(inf,zero,1.0)));
  printf("nan-in:%d\n",(int)std::isnan(std::fma(qnan,1.0,1.0)));
  printf("inf+-inf=nan:%d\n",(int)std::isnan(std::fma(inf,1.0,-inf)));
  // exact single-rounding: 2^53+1 cannot be represented
  volatile double big=9007199254740992.0;
  printf("exact-round=%d\n",(int)(std::fma(1.0,1.0,big)==big));
  return 0;
}
