// numeric/math/log10 — C++11 log10 / log10f / log10l
#include <cmath>
#include <cstdio>
#include <limits>
static int close(double x,double y,double tol){double d=x-y; if(d<0)d=-d; return d<=tol;}
int main(){
  printf("log10(1000)=%d log10(1)=%d log10(.1)=%d\n",(int)(std::log10(1000.0)==3.0),(int)(std::log10(1.0)==0.0),close(std::log10(0.1),-1.0,1e-15));
  printf("log10f=%d log10l=%d\n",(int)(std::log10(100.0f)==2.0f),(int)(std::log10(100.0L)==2.0L));
  volatile double zero=0.0, neg=-1.0, inf=std::numeric_limits<double>::infinity();
  printf("log10(0)=-inf:%d log10(-1)=nan:%d log10(inf)=inf:%d\n",(int)(std::log10(zero)==-inf),(int)std::isnan(std::log10(neg)),(int)(std::log10(inf)==inf));
  printf("log10(2)=%d\n",close(std::log10(2.0),0.30102999566398114,1e-15));
  return 0;
}
