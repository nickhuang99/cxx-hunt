// numeric/math/pow — C++11 pow / powf / powl (C11 Annex F special cases)
#include <cmath>
#include <cstdio>
#include <limits>
static int close(double x,double y,double tol){double d=x-y; if(d<0)d=-d; return d<=tol;}
int main(){
  printf("pow(2,10)=%d pow(2,-1)=%d\n",(int)(std::pow(2.0,10.0)==1024.0),close(std::pow(2.0,-1.0),0.5,0));
  printf("pow(-2,3)=%d pow(-2,.5)=nan:%d\n",(int)(std::pow(-2.0,3.0)==-8.0),(int)std::isnan(std::pow(-2.0,0.5)));
  printf("pow(0,0)=1:%d pow(x,0)=1:%d pow(0,-1)=inf:%d\n",(int)(std::pow(0.0,0.0)==1.0),(int)(std::pow(7.0,0.0)==1.0),(int)(std::pow(0.0,-1.0)==std::numeric_limits<double>::infinity()));
  volatile double qnan=std::numeric_limits<double>::quiet_NaN(), inf=std::numeric_limits<double>::infinity(), nz=-0.0;
  printf("pow(1,nan)=1:%d pow(nan,0)=1:%d\n",(int)(std::pow(1.0,qnan)==1.0),(int)(std::pow(qnan,0.0)==1.0));
  printf("pow(-0,-3)=-inf:%d pow(-1,inf)=1:%d\n",(int)(std::pow(nz,-3.0)==-inf),(int)(std::pow(-1.0,inf)==1.0));
  printf("pow(2,.5)=%d powf=%d powl=%d\n",close(std::pow(2.0,0.5),1.4142135623730951,1e-15),(int)(std::pow(2.0f,3.0f)==8.0f),(int)(std::pow(2.0L,3.0L)==8.0L));
  volatile double big=1e300;
  printf("overflow=%d\n",(int)(std::pow(big,2.0)==inf));
  return 0;
}
