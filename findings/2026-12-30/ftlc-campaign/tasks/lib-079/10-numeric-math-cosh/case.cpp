// numeric/math/cosh — C++11 [c.math] cosh/coshf/coshl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::cosh(0.5), 1.1276259652063807, 1e-12));
  std::printf("f=%d\n", nearf(std::coshf(0.5f), 1.1276259652063807f, 1e-05f));
  std::printf("l=%d\n", near((double)std::coshl(0.5L), 1.1276259652063807, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::cosh(nan)));
  return 0;
}
