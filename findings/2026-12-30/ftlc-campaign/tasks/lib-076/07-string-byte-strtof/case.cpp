// string/byte/strtof — std::strtof / strtod / strtold (C++11 [cstdlib])
#include <cstdlib>
#include <cerrno>
#include <cstdio>
#include <cmath>
int main(){
  char* end;
  float f=std::strtof("1.5abc",&end);
  double d=std::strtod("2.5e2",&end);
  long double ld=std::strtold("-0.25",&end);
  std::printf("f=%g d=%g ld=%g\n",(double)f,d,(double)ld);
  errno=0; double inf=std::strtod("1e999",&end);
  std::printf("inf=%d erange=%d nan=%d\n", std::isinf(inf), errno==ERANGE, std::isnan(std::strtod("nan",&end)));
  return 0;
}
