// numeric/ratio/ratio divide — std::ratio_divide (C++11 [ratio.arithmetic])
#include <ratio>
#include <cstdio>
#include <type_traits>
using S=std::ratio_divide<std::ratio<1,2>, std::ratio<2,1>>;
int main(){
  std::printf("=%lld/%lld isquarter=%d\n", (long long)S::num, (long long)S::den, (int)std::is_same<S,std::ratio<1,4>>::value);
  return 0;
}
