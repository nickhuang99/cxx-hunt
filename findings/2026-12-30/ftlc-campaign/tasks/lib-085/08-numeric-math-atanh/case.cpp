// DUPLICATE of lib-079/14-numeric-math-atanh (same page 'numeric/math/atanh', re-run in this batch)
// numeric/math/atanh — C++11 [c.math] atanh/atanhf/atanhl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::atanh(0.5), 0.5493061443340548, 1e-12));
  std::printf("f=%d\n", nearf(std::atanhf(0.5f), 0.5493061443340548f, 1e-05f));
  std::printf("l=%d\n", near((double)std::atanhl(0.5L), 0.5493061443340548, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::atanh(nan)));
  std::printf("domain_nan=%d\n", (int)std::isnan(std::atanh(2.0)));
  return 0;
}
