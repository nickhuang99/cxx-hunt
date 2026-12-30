#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (unsigned w=0;w<8;w++) std::printf("w%u c=%u iso=%u ok=%d\n", w, weekday{w}.c_encoding(), weekday{w}.iso_encoding(), (int)weekday{w}.ok());
  for (long long z : {-1000000LL,-719528LL,-100000LL,-7LL,-1LL,0LL,1LL,11016LL,19797LL,2932896LL}) std::printf("sd %lld -> %u\n", z, weekday{sys_days{days{z}}}.c_encoding());
  for (unsigned w=0;w<7;w++) for (int k=-10;k<=10;k+=5) { weekday wd{w}; auto x=wd+days{k}; std::printf("add %u %d -> %u diff=%lld\n", w,k,x.c_encoding(),(long long)(wd-x).count()); }
  weekday w{1}; ++w; std::printf("inc=%u ",w.c_encoding()); --w; std::printf("dec=%u\n",w.c_encoding());
  auto idx = weekday{3}[2]; auto wl = weekday{3}[last];
  std::printf("idx=%d \"%u\" %u wl=%d \"%u\"\n",(int)idx.ok(),idx.weekday().c_encoding(),idx.index(),(int)wl.ok(),wl.weekday().c_encoding());
  return 0;
}
