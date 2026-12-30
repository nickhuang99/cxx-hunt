// numeric/math/nan — C++11 nan / nanf / nanl
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
static uint64_t bits(double d){uint64_t u;memcpy(&u,&d,8);return u;}
static uint32_t bitsf(float f){uint32_t u;memcpy(&u,&f,4);return u;}
int main(){
  double a=std::nan("");
  printf("isnan=%d ne-self=%d\n",(int)std::isnan(a),(int)(a!=a));
  double b=std::nan("0x1234");
  printf("payload-lo=%llx\n",(unsigned long long)(bits(b)&0x7fffffffffffffffULL));
  float f=std::nanf("7");
  printf("nanf-isnan=%d payload=%x\n",(int)std::isnan(f),(unsigned)(bitsf(f)&0x7fffffffU));
  long double ld=std::nanl("3");
  printf("nanl-isnan=%d\n",(int)std::isnan(ld));
  double c=std::nan("  0x1p3"); // n-char-sequence: 0x1p3 is invalid for strtod hex? -> nan payload
  printf("strform-isnan=%d\n",(int)std::isnan(c));
  printf("signbit-pos=%d\n",(int)std::signbit(a));
  return 0;
}
