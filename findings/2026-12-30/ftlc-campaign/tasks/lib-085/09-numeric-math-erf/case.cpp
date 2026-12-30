// DUPLICATE of lib-079/15-numeric-math-erf (same page 'numeric/math/erf', re-run in this batch)
// numeric/math/erf — C++11 [c.math] erf/erff/erfl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::erf(0.5), 0.5204998778130465, 1e-12));
  std::printf("f=%d\n", nearf(std::erff(0.5f), 0.5204998778130465f, 1e-05f));
  std::printf("l=%d\n", near((double)std::erfl(0.5L), 0.5204998778130465, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::erf(nan)));
  return 0;
}
