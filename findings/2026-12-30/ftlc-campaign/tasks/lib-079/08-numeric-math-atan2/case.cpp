// numeric/math/atan2 — std::atan2(y,x) quadrants (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b){double d=a-b; if(d<0)d=-d; return d<1e-12;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("q1=%d q2=%d q3=%d q4=%d\n", near(std::atan2(1.0,1.0),0.7853981633974483), near(std::atan2(1.0,-1.0),2.356194490192345),
      near(std::atan2(-1.0,-1.0),-2.356194490192345), near(std::atan2(-1.0,1.0),-0.7853981633974483));
  std::printf("axis=%d %d zero=%d\n", near(std::atan2(0.0,1.0),0.0), near(std::atan2(1.0,0.0),1.5707963267948966), std::atan2(0.0,0.0)==0.0);
  std::printf("f=%d l=%d nan=%d inf=%d\n", (int)(std::atan2f(1.0f,1.0f)>0.78f&&std::atan2f(1.0f,1.0f)<0.79f),
      (int)(std::atan2l(1.0L,1.0L)>0.785L&&std::atan2l(1.0L,1.0L)<0.786L), std::isnan(std::atan2(nan,1.0)), near(std::atan2(inf,1.0),1.5707963267948966));
  return 0;
}
