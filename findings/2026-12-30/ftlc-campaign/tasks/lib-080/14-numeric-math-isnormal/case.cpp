// numeric/math/isnormal — std::isnormal (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  double den=std::numeric_limits<double>::denorm_min();
  std::printf("n=%d z=%d nz=%d sub=%d inf=%d nan=%d\n", std::isnormal(1.0)!=0, std::isnormal(0.0)!=0, std::isnormal(-0.0)!=0,
      std::isnormal(den)!=0, std::isnormal(std::numeric_limits<double>::infinity())!=0, std::isnormal(std::numeric_limits<double>::quiet_NaN())!=0);
  std::printf("min=%d max=%d\n", std::isnormal(std::numeric_limits<double>::min())!=0, std::isnormal(std::numeric_limits<double>::max())!=0);
  return 0;
}
