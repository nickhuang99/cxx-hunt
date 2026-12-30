#include <string>
#include <ranges>
#include <cstdio>
int main(){
  std::string src = "0123456", s = "abc";
  s.assign_range(std::ranges::subrange(src.begin()+2, src.begin()+5));
  std::printf("%s\n", s.c_str());
}
