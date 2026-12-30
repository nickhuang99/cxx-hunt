// string/multibyte/mbrtoc32 — UTF-8 -> UTF-32 (C++11 [cuchar])
#include <cuchar>
#include <cstdio>
#include <cstring>
int main(){
  const char src[]="\xE2\x82\xAC";
  std::mbstate_t st={}; char32_t c=0;
  size_t r=std::mbrtoc32(&c,src,std::strlen(src),&st);
  std::printf("r=%zu c=%X\n", r, (unsigned)c);
  char32_t d=0; std::mbstate_t st2={};
  size_t r2=std::mbrtoc32(&d,"\xF0\x9F\x98\x80",4,&st2);
  std::printf("r2=%zu d=%X\n", r2, (unsigned)d);
  return 0;
}
