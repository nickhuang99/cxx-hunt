// string/basic string/stof — std::stof / stod / stold (C++11 [string.conversions])
#include <string>
#include <cstdio>
#include <stdexcept>
int main(){
  std::size_t pos=0;
  float f=std::stof(" 1.5e1abc",&pos); double d=std::stod("0.25"); long double ld=std::stold("-2.5");
  std::printf("f=%g pos=%zu d=%g ld=%g\n", (double)f, pos, d, (double)ld);
  try { (void)std::stof("xyz"); } catch(const std::invalid_argument&){ std::printf("inval=1\n"); }
  try { (void)std::stod("1e999"); } catch(const std::out_of_range&){ std::printf("oor=1\n"); }
  return 0;
}
