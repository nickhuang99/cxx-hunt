#include <string_view>
#include <string>
#include <cstdio>
int main(){
  std::string_view s="hello world";
  std::printf("ew=%d ew2=%d empty=%d\n",
    (int)s.ends_with("world"),(int)s.ends_with("hello"),(int)s.ends_with(""));
  std::printf("str=%d\n",(int)std::string("abc").ends_with("bc"));
  return 0;
}
