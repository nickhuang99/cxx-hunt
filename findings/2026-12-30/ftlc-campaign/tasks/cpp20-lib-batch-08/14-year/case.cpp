#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (int y : {-400,-100,-4,-1,0,1900,2000,2023,2024,2100,2400}) std::printf("leap %d %d ok=%d\n", y, (int)year{y}.is_leap(), (int)year{y}.ok());
  std::printf("min=%d max=%d\n",(int)year::min(),(int)year::max());
  std::printf("okb=%d %d %d\n",(int)year{-32768}.ok(),(int)year{32767}.ok(),(int)year{32768}.ok());
  year y{2024}; std::printf("inc=%d\n",(int)++y); --y; --y; std::printf("dec=%d\n",(int)y);
  std::printf("neg=%d plus=%d add=%d sub=%d diff=%lld\n",(int)(-year{2024}),(int)(+year{2024}),(int)(year{2024}+years{10}),(int)(year{2024}-years{10}),(long long)(year{2024}-year{2000}).count());
  y += years{3}; y -= years{1}; std::printf("acc=%d\n",(int)y);
  std::printf("cmp=%d %d\n",(int)(year{2020}<year{2021}),(int)(year{2020}==year{2020}));
  return 0;
}
