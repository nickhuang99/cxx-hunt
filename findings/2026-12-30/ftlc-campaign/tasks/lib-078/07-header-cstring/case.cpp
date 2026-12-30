// header/cstring — <cstring>: memcpy/memmove/memset/strlen/strcmp/strchr/memchr (C++11 [cstring])
#include <cstring>
#include <cstdio>
int main(){
  char b[32]="hello"; char c[32]={0};
  std::memcpy(c,b,6); std::printf("cpy=%s len=%zu\n", c, std::strlen(c));
  std::memmove(c+2,c,4); c[6]=0; std::printf("mv=%s\n", c);
  std::memset(c,'x',3); c[3]=0; std::printf("set=%s\n", c);
  std::printf("cmp=%d ch=%d mch=%d\n", (int)(std::strcmp("a","b")<0), (int)(std::strchr("abc",'b')!=nullptr), (int)(std::memchr("abc",'c',3)!=nullptr));
  return 0;
}
