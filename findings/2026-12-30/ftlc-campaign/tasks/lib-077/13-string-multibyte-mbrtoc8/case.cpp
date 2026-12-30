// string/multibyte/mbrtoc8 — C++20 only ([cuchar.syn], P0482/P2515); under -std=c++11 it must not be declared
#include <cuchar>
#include <cstdio>
#include <cstring>
int main(){
  std::mbstate_t st={}; char8_t out[8]={0};
  size_t r=std::mbrtoc8(out,"A",1,&st);
  std::printf("r=%zu c=%u\n", r, (unsigned)out[0]);
  return 0;
}
