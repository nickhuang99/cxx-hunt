// string/byte/isxdigit — std::isxdigit (C++11 [cctype])
#include <cctype>
#include <cstdio>
int main(){
  int n=0; const char* s="09afAFgG";
  for(const char* p=s; *p; ++p) n += std::isxdigit((unsigned char)*p)!=0;
  std::printf("count=%d zero=%d eof=%d space=%d\n", n, std::isxdigit('0')!=0, std::isxdigit(EOF)==0, std::isxdigit(' ')!=0);
  return 0;
}
