// DUPLICATE of lib-079/18-numeric-math-lgamma (same page 'numeric/math/lgamma', re-run in this batch)
// numeric/math/lgamma — C++11 [c.math] lgamma/lgammaf/lgammal
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::lgamma(5.0), 3.178053830347945, 1e-09));
  std::printf("f=%d\n", nearf(std::lgammaf(5.0f), 3.178053830347945f, 0.001f));
  std::printf("l=%d\n", near((double)std::lgammal(5.0L), 3.178053830347945, 1e-09));
  std::printf("nan=%d\n", (int)std::isnan(std::lgamma(nan)));
  return 0;
}
