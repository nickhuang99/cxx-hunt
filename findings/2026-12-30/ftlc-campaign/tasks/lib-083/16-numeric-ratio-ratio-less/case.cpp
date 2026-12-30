// numeric/ratio/ratio less — std::ratio_less (C++11 [ratio.comparison])
#include <ratio>
#include <cstdio>
int main(){
  std::printf("t=%d f=%d eq=%d\n", (int)std::ratio_less<std::ratio<1,3>, std::ratio<1,2>>::value, (int)std::ratio_less<std::ratio<1,2>, std::ratio<1,3>>::value, (int)std::ratio_less<std::ratio<1,2>, std::ratio<2,4>>::value);
  std::printf("neg=%d\n", (int)std::ratio_less<std::ratio<-1,2>, std::ratio<-1,3>>::value);
  return 0;
}
