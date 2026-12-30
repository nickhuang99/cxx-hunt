// string/byte/isblank — std::isblank (C++11 [cctype]/C99)
#include <cctype>
#include <cstdio>
int main(){
  const char s[]=" \t\na";
  int n=0; for(int i=0;i<4;i++) n += std::isblank((unsigned char)s[i])!=0;
  std::printf("blanks=%d alpha=%d nul=%d eof=%d\n", n, std::isblank('a')!=0, std::isblank('\0')!=0, std::isblank(EOF)==0);
  std::printf("space=%d vtab=%d tab=%d nl=%d\n", std::isblank(' ')!=0, std::isblank('\v')!=0, std::isblank('\t')!=0, std::isblank('\n')!=0);
  return 0;
}
