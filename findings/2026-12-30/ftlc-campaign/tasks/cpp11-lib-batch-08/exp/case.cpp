// numeric/math/exp — C++11 exp / expf / expl
#include <cmath>
#include <cstdio>
#include <limits>
static int close(double x,double y,double tol){double d=x-y; if(d<0)d=-d; return d<=tol;}
int main(){
  printf("exp0=%d exp1=%d\n",(int)(std::exp(0.0)==1.0),close(std::exp(1.0),2.71828182845904523536,1e-15));
  printf("expf=%d expl=%d\n",close(std::exp(1.0f),2.7182817,1e-6),(int)close((double)std::exp(1.0L),2.71828182845904523536,1e-15));
  printf("exp-neg=%d exp-small-close=%d\n",close(std::exp(-1.0),0.3678794411714423,1e-15),close(std::exp(1e-10),1.0,1e-9));
  volatile double inf=std::numeric_limits<double>::infinity(), qnan=std::numeric_limits<double>::quiet_NaN();
  printf("exp-inf0=%d exp-neg-inf0=%d exp-nan=%d\n",(int)(std::exp(inf)==inf),(int)(std::exp(-inf)==0.0),(int)std::isnan(std::exp(qnan)));
  volatile double big=1000.0;
  printf("overflow-inf=%d\n",(int)(std::exp(big)==inf));
  return 0;
}
