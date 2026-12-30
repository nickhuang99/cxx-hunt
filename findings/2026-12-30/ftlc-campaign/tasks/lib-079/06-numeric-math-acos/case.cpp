// numeric/math/acos — C++11 [c.math] acos/acosf/acosl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::acos(0.5), 1.0471975511965979, 1e-12));
  std::printf("f=%d\n", nearf(std::acosf(0.5f), 1.0471975511965979f, 1e-05f));
  std::printf("l=%d\n", near((double)std::acosl(0.5L), 1.0471975511965979, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::acos(nan)));
  std::printf("domain_nan=%d\n", (int)std::isnan(std::acos(2.0)));
  return 0;
}
