// string/multibyte/c32rtomb — UTF-32 -> UTF-8 (C++11 [cuchar])
#include <cuchar>
#include <cstdio>
int main(){
  std::mbstate_t st={}; char buf[16]={0};
  size_t r=std::c32rtomb(buf,(char32_t)0x20AC,&st);
  std::printf("r=%zu b=%02x%02x%02x\n", r, (unsigned char)buf[0], (unsigned char)buf[1], (unsigned char)buf[2]);
  char buf2[16]={0}; std::mbstate_t st2={};
  size_t r2=std::c32rtomb(buf2,(char32_t)0x1F600,&st2);
  std::printf("r2=%zu b2=%02x%02x%02x%02x\n", r2, (unsigned char)buf2[0], (unsigned char)buf2[1], (unsigned char)buf2[2], (unsigned char)buf2[3]);
  return 0;
}
