// numeric/ratio/ratio add — std::ratio_add (C++11 [ratio.arithmetic])
#include <ratio>
#include <cstdio>
#include <type_traits>
using S=std::ratio_add<std::ratio<1,3>, std::ratio<1,6>>;
int main(){
  std::printf("1/3+1/6=%lld/%lld ishalf=%d\n", (long long)S::num, (long long)S::den, (int)std::is_same<S,std::ratio<1,2>>::value);
  std::printf("neg=%d\n", (int)(std::ratio_add<std::ratio<1,2>, std::ratio<-1,2>>::num==0));
  return 0;
}
