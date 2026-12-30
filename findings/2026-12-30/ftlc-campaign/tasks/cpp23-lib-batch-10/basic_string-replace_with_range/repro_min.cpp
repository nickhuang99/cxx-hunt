#include <string>
#include <ranges>
#include <cstdio>
int main(){
  std::string src = "0123456", s = "abcdef";
  s.replace_with_range(s.begin()+1, s.begin()+3, std::ranges::subrange(src.begin()+2, src.begin()+5));
  std::printf("%s\n", s.c_str());
}
