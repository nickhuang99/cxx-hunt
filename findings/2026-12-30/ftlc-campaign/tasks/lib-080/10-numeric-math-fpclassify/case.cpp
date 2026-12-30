// numeric/math/fpclassify — std::fpclassify vs FP_NAN/INFINITE/ZERO/SUBNORMAL/NORMAL (C++11 [c.math])
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  double inf=std::numeric_limits<double>::infinity(), nan=std::numeric_limits<double>::quiet_NaN();
  double den=std::numeric_limits<double>::denorm_min();
  std::printf("nan=%d inf=%d zero=%d nzero=%d sub=%d nrm=%d\n",
    (int)(std::fpclassify(nan)==FP_NAN),(int)(std::fpclassify(-inf)==FP_INFINITE),
    (int)(std::fpclassify(0.0)==FP_ZERO),(int)(std::fpclassify(-0.0)==FP_ZERO),
    (int)(std::fpclassify(den)==FP_SUBNORMAL),(int)(std::fpclassify(1.0)==FP_NORMAL));
  std::printf("f=%d l=%d\n", (int)(std::fpclassify(1.0f)==FP_NORMAL), (int)(std::fpclassify(1.0L)==FP_NORMAL));
  std::printf("distinct=%d\n", (int)(FP_NAN!=FP_INFINITE && FP_INFINITE!=FP_ZERO && FP_ZERO!=FP_SUBNORMAL && FP_SUBNORMAL!=FP_NORMAL));
  return 0;
}
