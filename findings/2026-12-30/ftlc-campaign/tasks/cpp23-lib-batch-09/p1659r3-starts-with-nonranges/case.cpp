#include <string_view>
#include <cstdio>
int main(){
  std::string_view s="hello world";
  std::printf("sw=%d sw2=%d empty=%d\n",
    (int)s.starts_with("hello"),(int)s.starts_with("world"),(int)s.starts_with(""));
  std::printf("sv=%d\n",(int)std::string_view("abc").starts_with('a'));
  return 0;
}
