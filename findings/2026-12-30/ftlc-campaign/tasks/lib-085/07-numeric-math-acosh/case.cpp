// DUPLICATE of lib-079/13-numeric-math-acosh (same page 'numeric/math/acosh', re-run in this batch)
// numeric/math/acosh — C++11 [c.math] acosh/acoshf/acoshl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::acosh(2.0), 1.3169578969248166, 1e-12));
  std::printf("f=%d\n", nearf(std::acoshf(2.0f), 1.3169578969248166f, 1e-05f));
  std::printf("l=%d\n", near((double)std::acoshl(2.0L), 1.3169578969248166, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::acosh(nan)));
  std::printf("domain_nan=%d\n", (int)std::isnan(std::acosh(0.5)));
  return 0;
}
