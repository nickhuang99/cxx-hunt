// numeric/math/NAN — C++11 <cmath> macro NAN
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
static uint64_t bits(double d){uint64_t u;memcpy(&u,&d,8);return u;}
int main(){
  float fn = NAN;
  printf("float-nan=%d\n", (int)(fn!=fn));
  printf("dbl-isnan=%d\n", (int)std::isnan((double)NAN));
  printf("isnan-f=%d\n", (int)std::isnan(fn));
  printf("ne-self=%d\n", (int)(NAN!=NAN));
  printf("quiet-bit-set=%d\n", (int)((bits((double)NAN)>>51)&1));
  printf("signbit=%d\n", (int)std::signbit((double)NAN));
  printf("sizeof-float=%d\n", (int)sizeof(fn));
  // negative case: isnan of ordinary values must be false
  printf("finite-notnan=%d\n", (int)(!std::isnan(0.0) && !std::isnan(-1.5)));
  return 0;
}
