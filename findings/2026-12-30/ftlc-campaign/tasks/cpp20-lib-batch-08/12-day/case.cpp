#include <chrono>
#include <cstdio>
#include <ostream>
using namespace std::chrono;
using namespace std::chrono_literals;
int main(){
  for (unsigned v=0; v<=35; v++) std::printf("ok %u %d\n", v, (int)day{v}.ok());
  day d{15};
  ++d; std::printf("inc=%u ",(unsigned)d); --d; std::printf("dec=%u\n",(unsigned)d);
  unsigned post=(unsigned)(d++); std::printf("post=%u now=%u\n",post,(unsigned)d);
  day a{1}, b{15};
  std::printf("diff=%lld cmp=%d %d\n",(long long)(b-a).count(),(int)(a<b),(int)(a==b));
  std::printf("add=%u sub=%u\n",(unsigned)(a+days{31}),(unsigned)(b-days{5}));
  day x{1}; x += days{31}; std::printf("pe=%u ok=%d\n",(unsigned)x,(int)x.ok());
  // literal in its standard namespace
  auto lit = std::literals::chrono_literals::operator""d(15ULL);
  std::printf("lit=%u eq=%d\n",(unsigned)lit,(int)(lit==day{15}));
  return 0;
}
