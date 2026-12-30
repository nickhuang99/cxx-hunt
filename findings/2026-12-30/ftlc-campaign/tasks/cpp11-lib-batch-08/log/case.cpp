// numeric/math/log — C++11 log / logf / logl
#include <cmath>
#include <cstdio>
#include <limits>
static int close(double x,double y,double tol){double d=x-y; if(d<0)d=-d; return d<=tol;}
int main(){
  printf("log1=%d loge=%d\n",(int)(std::log(1.0)==0.0),close(std::log(2.71828182845904523536),1.0,1e-15));
  printf("logf=%d logl=%d\n",close(std::log(2.7182817f),1.0,1e-6),(int)(std::log(1.0L)==0.0L));
  printf("log(8,2)=%d\n",close(std::log(8.0)/std::log(2.0),3.0,1e-14));
  volatile double zero=0.0, neg=-1.0, inf=std::numeric_limits<double>::infinity(), qnan=std::numeric_limits<double>::quiet_NaN();
  printf("log0-neg-inf=%d log-neg-nan=%d\n",(int)(std::log(zero)==-inf),(int)std::isnan(std::log(neg)));
  printf("log-inf=%d log-nan=%d\n",(int)(std::log(inf)==inf),(int)std::isnan(std::log(qnan)));
  return 0;
}
