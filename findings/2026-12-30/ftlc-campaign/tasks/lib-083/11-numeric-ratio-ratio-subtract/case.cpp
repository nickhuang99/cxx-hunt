// numeric/ratio/ratio subtract — std::ratio_subtract (C++11 [ratio.arithmetic])
#include <ratio>
#include <cstdio>
#include <type_traits>
using S=std::ratio_subtract<std::ratio<1,2>, std::ratio<1,3>>;
int main(){
  std::printf("=%lld/%lld issixth=%d\n", (long long)S::num, (long long)S::den, (int)std::is_same<S,std::ratio<1,6>>::value);
  std::printf("neg=%d\n", (int)(std::ratio_subtract<std::ratio<1,3>, std::ratio<1,2>>::num==-1));
  return 0;
}
