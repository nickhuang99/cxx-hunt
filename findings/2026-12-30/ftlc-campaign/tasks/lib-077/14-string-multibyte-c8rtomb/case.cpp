// string/multibyte/c8rtomb — C++20 only ([cuchar.syn]); under -std=c++11 it must not be declared
#include <cuchar>
#include <cstdio>
int main(){
  std::mbstate_t st={}; char buf[8]={0};
  size_t r=std::c8rtomb(buf, (char8_t)u'A', &st);
  std::printf("r=%zu b=%02x\n", r, (unsigned char)buf[0]);
  return 0;
}
