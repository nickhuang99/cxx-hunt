// DUPLICATE of lib-079/16-numeric-math-erfc (same page 'numeric/math/erfc', re-run in this batch)
// numeric/math/erfc — C++11 [c.math] erfc/erfcf/erfcl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::erfc(0.5), 0.4795001221869535, 1e-12));
  std::printf("f=%d\n", nearf(std::erfcf(0.5f), 0.4795001221869535f, 1e-05f));
  std::printf("l=%d\n", near((double)std::erfcl(0.5L), 0.4795001221869535, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::erfc(nan)));
  return 0;
}
