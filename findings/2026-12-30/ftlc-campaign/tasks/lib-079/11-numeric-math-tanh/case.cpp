// numeric/math/tanh — C++11 [c.math] tanh/tanhf/tanhl
#include <cmath>
#include <cstdio>
#include <limits>
static int near(double a,double b,double tol){double d=a-b; if(d<0)d=-d; return d<=tol;}
static int nearf(float a,float b,float tol){float d=a-b; if(d<0)d=-d; return d<=tol;}
int main(){
  volatile double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  std::printf("pos=%d\n", near(std::tanh(0.5), 0.46211715726000974, 1e-12));
  std::printf("f=%d\n", nearf(std::tanhf(0.5f), 0.46211715726000974f, 1e-05f));
  std::printf("l=%d\n", near((double)std::tanhl(0.5L), 0.46211715726000974, 1e-12));
  std::printf("nan=%d\n", (int)std::isnan(std::tanh(nan)));
  return 0;
}
