// numeric/math/tan — C++11 [c.math] tan/tanf/tanl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::tan(0.5), 0.5463024898437905, 1e-12));
  std::printf("f=%d\n", nearf(std::tanf(0.5f), 0.5463024898437905f, 1e-05f));
  std::printf("l=%d\n", near((double)std::tanl(0.5L), 0.5463024898437905, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::tan(nan)));
  return 0;
}
