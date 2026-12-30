// numeric/fenv/FE round — FE_DOWNWARD/FE_TONEAREST/FE_TOWARDZERO/FE_UPWARD values
#include <cfenv>
#include <cstdio>
int main(){
  std::printf("distinct=%d\n", (int)(FE_DOWNWARD!=FE_TONEAREST && FE_TONEAREST!=FE_TOWARDZERO && FE_TOWARDZERO!=FE_UPWARD));
  int ok=1;
  const int modes[4]={FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO, FE_TONEAREST};
  for(int i=0;i<4;i++){ if(std::fesetround(modes[i])!=0) ok=0; if(std::fegetround()!=modes[i]) ok=0; }
  std::printf("roundtrip=%d\n", ok);
  std::fesetround(FE_TONEAREST);
  return 0;
}
