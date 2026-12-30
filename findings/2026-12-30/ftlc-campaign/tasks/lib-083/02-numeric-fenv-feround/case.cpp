// numeric/fenv/feround — fegetround / fesetround (C++11 [cfenv])
#include <cfenv>
#include <cstdio>
int main(){
  int d=std::fegetround();
  std::printf("default_tonear=%d\n", (int)(d==FE_TONEAREST));
  int r1=std::fesetround(FE_UPWARD);
  volatile double x=1.0/3.0; (void)x;
  std::printf("set_up=%d now_up=%d\n", r1, (int)(std::fegetround()==FE_UPWARD));
  int r2=std::fesetround(FE_DOWNWARD); std::printf("down=%d %d\n", r2, (int)(std::fegetround()==FE_DOWNWARD));
  std::fesetround(FE_TONEAREST);
  std::printf("restored=%d bad=%d\n", (int)(std::fegetround()==FE_TONEAREST), std::fesetround(9999)!=0);
  return 0;
}
