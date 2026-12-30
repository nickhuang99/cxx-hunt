// DUPLICATE of lib-080/06-numeric-math-ilogb (same page 'numeric/math/ilogb', re-run in this batch)
// numeric/math/ilogb — std::ilogb(x): unbiased exponent as int (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
#include <cerrno>
int main(){
  std::printf("8=%d 1=%d 0.5=%d\n", std::ilogb(8.0), std::ilogb(1.0), std::ilogb(0.5));
  std::printf("f=%d l=%d\n", std::ilogb(8.0f), std::ilogb(8.0L));
  volatile double z=0.0, nan=std::numeric_limits<double>::quiet_NaN(), inf=std::numeric_limits<double>::infinity();
  errno=0; int iz=std::ilogb(z);
  std::printf("zero=%d erange=%d\n", iz, errno==ERANGE);
  std::printf("nan=%d inf=%d\n", std::ilogb(nan), std::ilogb(inf));
  return 0;
}
