// numeric/ratio/ratio less equal — std::ratio_less_equal (C++11 [ratio.comparison])
#include <ratio>
#include <cstdio>
int main(){
  std::printf("lt=%d eq=%d gt=%d\n", (int)std::ratio_less_equal<std::ratio<1,3>, std::ratio<1,2>>::value, (int)std::ratio_less_equal<std::ratio<1,2>, std::ratio<2,4>>::value, (int)std::ratio_less_equal<std::ratio<1,2>, std::ratio<1,3>>::value);
  return 0;
}
