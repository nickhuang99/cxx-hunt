// numeric/math/cos — C++11 [c.math] cos/cosf/cosl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::cos(0.5), 0.8775825618903728, 1e-12));
  std::printf("f=%d\n", nearf(std::cosf(0.5f), 0.8775825618903728f, 1e-05f));
  std::printf("l=%d\n", near((double)std::cosl(0.5L), 0.8775825618903728, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::cos(nan)));
  return 0;
}
