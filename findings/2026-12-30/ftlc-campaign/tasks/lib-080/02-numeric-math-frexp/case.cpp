// numeric/math/frexp — std::frexp(x,&e): x = m*2^e, m in [0.5,1) (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  int e=0; double m=std::frexp(8.0,&e); std::printf("8-> m=%g e=%d\n", m, e);
  m=std::frexp(0.5,&e); std::printf("0.5-> m=%g e=%d\n", m, e);
  m=std::frexp(0.0,&e); std::printf("0-> m=%d e=%d\n", m==0.0, e);
  m=std::frexp(-3.5,&e); std::printf("-3.5-> ok=%d e=%d\n", (int)(m<0&&m>=-1&&m<0), e);
  int ef=0; float mf=std::frexpf(8.0f,&ef); std::printf("f=%g %d\n",(double)mf,ef);
  int el=0; long double ml=std::frexpl(8.0L,&el); std::printf("l=%g %d\n",(double)ml,el);
  volatile double nan=std::numeric_limits<double>::quiet_NaN(); double mn=std::frexp(nan,&e);
  std::printf("nan=%d\n", (int)std::isnan(mn));
  return 0;
}
