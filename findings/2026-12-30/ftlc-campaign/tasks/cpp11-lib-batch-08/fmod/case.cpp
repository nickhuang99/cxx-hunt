// numeric/math/fmod — C++11 fmod / fmodf / fmodl
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  volatile double a=5.3, b=2.0, na=-5.3, nb=-2.0, z=0.0;
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  printf("fmod(5.3,2)=%.1f\n", std::fmod(a,b));
  printf("sign-follows-x=%d\n",(int)(std::fmod(na,b)==-std::fmod(a,b)));
  printf("fmod-f=%d fmod-l=%d\n",(int)(std::fmod(5.5f,2.0f)==1.5f),(int)(std::fmod(7.0L,2.5L)==2.0L));
  printf("fmod-inf=%d fmod-nan=%d fmod-zero=%d\n",(int)std::isnan(std::fmod(inf,b)),(int)std::isnan(std::fmod(a,nan)),(int)(std::fmod(a,z)!=std::fmod(a,z)));
  printf("fmod(x,inf)=%d\n",(int)(std::fmod(a,inf)==a));
  printf("exact=%d\n",(int)(std::fmod(10.0,3.0)==1.0));
  return 0;
}
