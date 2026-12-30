// numeric/math/sin — C++11 [c.math] sin/sinf/sinl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::sin(0.5), 0.479425538604203, 1e-12));
  std::printf("f=%d\n", nearf(std::sinf(0.5f), 0.479425538604203f, 1e-05f));
  std::printf("l=%d\n", near((double)std::sinl(0.5L), 0.479425538604203, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::sin(nan)));
  return 0;
}
