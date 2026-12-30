// DUPLICATE of lib-080/08-numeric-math-nextafter (same page 'numeric/math/nextafter', re-run in this batch)
// numeric/math/nextafter — std::nextafter / nexttoward next representable value (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  double up=std::nextafter(1.0,2.0), dn=std::nextafter(1.0,0.0);
  std::printf("up>1=%d dn<1=%d\n", up>1.0, dn<1.0);
  std::printf("up=%d dn=%d\n", std::nextafter(up,1.0)==1.0, std::nextafter(dn,1.0)==1.0);
  std::printf("f=%d l=%d\n", std::nextafterf(1.0f,2.0f)>1.0f, std::nextafterl(1.0L,2.0L)>1.0L);
  std::printf("toward=%d\n", std::nexttoward(1.0, 2.0L) == up);
  volatile double inf=std::numeric_limits<double>::infinity();
  std::printf("max_to_inf=%d inf_to_max=%d\n", std::nextafter(std::numeric_limits<double>::max(), inf)==inf, std::nextafter(inf,0.0)==std::numeric_limits<double>::max());
  std::printf("same=%d\n", std::nextafter(1.0,1.0)==1.0);
  return 0;
}
