// numeric/ratio/ratio equal — std::ratio_equal (C++11 [ratio.comparison])
#include <ratio>
#include <cstdio>
int main(){
  std::printf("t=%d f=%d\n", (int)std::ratio_equal<std::ratio<1,2>, std::ratio<2,4>>::value, (int)std::ratio_equal<std::ratio<1,2>, std::ratio<1,3>>::value);
  std::printf("neg=%d\n", (int)std::ratio_equal<std::ratio<-1,2>, std::ratio<1,-2>>::value);
  return 0;
}
