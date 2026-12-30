// numeric/math/FP categories — C++11 fpclassify / isfinite / isnormal / FP_* macros
#include <cmath>
#include <cstdio>
#include <limits>
int main(){
  double inf=std::numeric_limits<double>::infinity();
  double nan=std::numeric_limits<double>::quiet_NaN();
  double den=std::numeric_limits<double>::denorm_min();
  double nrm=1.0, z=0.0, nz=-0.0;
  printf("vals=%d/%d/%d/%d/%d\n",(int)FP_NAN,(int)FP_INFINITE,(int)FP_ZERO,(int)FP_SUBNORMAL,(int)FP_NORMAL);
  printf("cls: nan=%d inf=%d zero=%d nzero=%d sub=%d normal=%d\n",
    (int)(std::fpclassify(nan)==FP_NAN),(int)(std::fpclassify(inf)==FP_INFINITE),
    (int)(std::fpclassify(z)==FP_ZERO),(int)(std::fpclassify(nz)==FP_ZERO),
    (int)(std::fpclassify(den)==FP_SUBNORMAL),(int)(std::fpclassify(nrm)==FP_NORMAL));
  // categories are mutually exclusive
  int a=std::fpclassify(nrm), b=std::fpclassify(den), c=std::fpclassify(nan);
  printf("distinct=%d\n",(int)(a!=b&&b!=c&&a!=c));
  printf("finite: nrm=%d den=%d inf=%d nan=%d\n",(int)std::isfinite(nrm),(int)std::isfinite(den),(int)std::isfinite(inf),(int)std::isfinite(nan));
  printf("normal: nrm=%d den=%d zero=%d\n",(int)std::isnormal(nrm),(int)std::isnormal(den),(int)std::isnormal(z));
  printf("float-sub=%d longdbl-inf=%d\n",(int)(std::fpclassify(std::numeric_limits<float>::denorm_min())==FP_SUBNORMAL),
     (int)(std::fpclassify(std::numeric_limits<long double>::infinity())==FP_INFINITE));
  return 0;
}
