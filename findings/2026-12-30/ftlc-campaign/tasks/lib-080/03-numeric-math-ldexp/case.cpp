// numeric/math/ldexp — std::ldexp(m,e) = m * 2^e (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  std::printf("a=%d b=%d c=%d\n", std::ldexp(0.5,4)==8.0, std::ldexp(1.0,-1)==0.5, std::ldexp(3.0,0)==3.0);
  std::printf("f=%d l=%d\n", std::ldexpf(0.5f,4)==8.0f, std::ldexpl(0.5L,4)==8.0L);
  std::printf("under=%d\n", std::ldexp(1.0,-2000)==0.0);
  volatile double inf=std::numeric_limits<double>::infinity();
  std::printf("ov=%d inf=%d\n", std::isinf(std::ldexp(1.0,10000)), std::isinf(std::ldexp(inf,1)));
  std::printf("int-arg=%d\n", std::ldexp(1,3)==8.0);
  return 0;
}
