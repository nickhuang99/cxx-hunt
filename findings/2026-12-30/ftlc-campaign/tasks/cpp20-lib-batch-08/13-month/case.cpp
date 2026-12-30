#include <chrono>
#include <cstdio>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  auto euclid=[](long long n){ long long r=n%12; return r<0?r+12:r; };
  int bad=0;
  for (unsigned m=0;m<=255;m++) for (int n=-30;n<=30;n++) {
    unsigned got=(unsigned)(month{m}+months{n});
    unsigned want=(unsigned)(euclid((long long)m+n-1)+1);
    if (got!=want) ++bad;
  }
  std::printf("sweep_bad=%d\n", bad);
  for (unsigned a=1;a<=12;a++) for (unsigned b=1;b<=12;b++) std::printf("%u-%u=%lld ", a,b,(long long)(month{a}-month{b}).count());
  std::printf("\n");
  std::printf("ok=%d %d %d\n",(int)month{0}.ok(),(int)month{12}.ok(),(int)month{13}.ok());
  month m{12}; ++m; std::printf("inc=%u\n",(unsigned)m);
  --m; --m; std::printf("dec=%u\n",(unsigned)m);
  auto lit = std::literals::chrono_literals::operator""d(15ULL); (void)lit;
  std::printf("md=%d\n",(int)(month{3}/day{15}).ok());
  return 0;
}
