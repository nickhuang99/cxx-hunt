#include <string>
#include <ranges>
#include <cstdio>
int main(){
  const char* p = "XYZ";
  std::string s = "abc";
  s.assign_range(std::ranges::subrange(p, p+2));
  std::printf("%s\n", s.c_str());
}
