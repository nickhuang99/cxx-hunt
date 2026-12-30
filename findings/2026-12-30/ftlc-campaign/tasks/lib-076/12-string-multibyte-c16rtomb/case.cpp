// string/multibyte/c16rtomb — UTF-16 -> UTF-8 (C++11 [cuchar])
#include <cuchar>
#include <climits>
#include <cstdio>
int main(){
  std::mbstate_t st={}; char buf[16]={0};
  size_t r=std::c16rtomb(buf,(char16_t)u'A',&st);
  std::printf("r=%zu b=%02x\n", r, (unsigned char)buf[0]);
  char buf2[16]={0}; std::mbstate_t st2={};
  size_t r2=std::c16rtomb(buf2,(char16_t)0x20AC,&st2);
  std::printf("r2=%zu b2=%02x%02x%02x\n", r2, (unsigned char)buf2[0], (unsigned char)buf2[1], (unsigned char)buf2[2]);
  return 0;
}
