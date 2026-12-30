// numeric/ratio/ratio greater — std::ratio_greater (C++11 [ratio.comparison])
#include <ratio>
#include <cstdio>
int main(){
  std::printf("t=%d f=%d eq=%d\n", (int)std::ratio_greater<std::ratio<1,2>, std::ratio<1,3>>::value, (int)std::ratio_greater<std::ratio<1,3>, std::ratio<1,2>>::value, (int)std::ratio_greater<std::ratio<1,2>, std::ratio<2,4>>::value);
  return 0;
}
