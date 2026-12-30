// numeric/math/modf — std::modf(x,&i): split into integral and fractional parts (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  double ip=0; double fp=std::modf(3.25,&ip);
  std::printf("fp=%g ip=%g\n", fp, ip);
  fp=std::modf(-3.25,&ip); std::printf("neg fp=%g ip=%g\n", fp, ip);
  fp=std::modf(-0.75,&ip); std::printf("negzero=%d ip=%d fp=%g\n", (int)std::signbit(ip), (int)(ip==0.0), fp);
  float ipf=0; float fpf=std::modff(1.5f,&ipf); std::printf("f=%g %g\n",(double)fpf,(double)ipf);
  long double ipl=0; long double fpl=std::modfl(-1.5L,&ipl); std::printf("l=%g %g\n",(double)fpl,(double)ipl);
  volatile double inf=std::numeric_limits<double>::infinity();
  fp=std::modf(inf,&ip); std::printf("inf: fp_nan=%d ip_inf=%d\n", (int)std::isnan(fp), std::isinf(ip));
  return 0;
}
