// DUPLICATE of lib-079/12-numeric-math-asinh (same page 'numeric/math/asinh', re-run in this batch)
// numeric/math/asinh — C++11 [c.math] asinh/asinhf/asinhl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::asinh(0.5), 0.48121182505960347, 1e-12));
  std::printf("f=%d\n", nearf(std::asinhf(0.5f), 0.48121182505960347f, 1e-05f));
  std::printf("l=%d\n", near((double)std::asinhl(0.5L), 0.48121182505960347, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::asinh(nan)));
  return 0;
}
