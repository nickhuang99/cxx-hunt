// numeric/ratio/ratio greater equal — std::ratio_greater_equal (C++11 [ratio.comparison])
#include <ratio>
#include <cstdio>
int main(){
  std::printf("gt=%d eq=%d lt=%d\n", (int)std::ratio_greater_equal<std::ratio<1,2>, std::ratio<1,3>>::value, (int)std::ratio_greater_equal<std::ratio<1,2>, std::ratio<2,4>>::value, (int)std::ratio_greater_equal<std::ratio<1,3>, std::ratio<1,2>>::value);
  return 0;
}
