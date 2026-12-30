// numeric/ratio/ratio multiply — std::ratio_multiply (C++11 [ratio.arithmetic])
#include <ratio>
#include <cstdio>
#include <type_traits>
using S=std::ratio_multiply<std::ratio<2,3>, std::ratio<3,4>>;
int main(){
  std::printf("=%lld/%lld ishalf=%d\n", (long long)S::num, (long long)S::den, (int)std::is_same<S,std::ratio<1,2>>::value);
  std::printf("kilo_milli=%d\n", (int)std::is_same<std::ratio_multiply<std::kilo,std::milli>,std::ratio<1>>::value);
  return 0;
}
