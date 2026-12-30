// numeric/ratio/ratio — std::ratio<N,D> normalized compile-time rational; ratio<120,60> == ratio<2> (C++11 [ratio])
#include <ratio>
#include <cstdio>
#include <type_traits>
using R=std::ratio<2,4>;
int main(){
  std::printf("num=%lld den=%lld eq=%d\n", (long long)R::num, (long long)R::den, (int)std::is_same<R,std::ratio<1,2>>::value);
  std::printf("milli=%lld micro=%lld\n", (long long)std::milli::den, (long long)std::micro::den);
  std::printf("kilo_num=%lld\n", (long long)std::kilo::num);
  std::printf("neg=%d\n", (int)(std::ratio<-1,2>::num==-1 && std::ratio<-1,2>::den==2));
  return 0;
}
