// DUPLICATE of lib-079/17-numeric-math-tgamma (same page 'numeric/math/tgamma', re-run in this batch)
// numeric/math/tgamma — C++11 [c.math] tgamma/tgammaf/tgammal
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::tgamma(5.0), 24.0, 1e-09));
  std::printf("f=%d\n", nearf(std::tgammaf(5.0f), 24.0f, 0.001f));
  std::printf("l=%d\n", near((double)std::tgammal(5.0L), 24.0, 1e-09));
  std::printf("nan=%d\n", (int)std::isnan(std::tgamma(nan)));
  std::printf("domain_nan=%d\n", (int)std::isnan(std::tgamma(0.0)));
  return 0;
}
