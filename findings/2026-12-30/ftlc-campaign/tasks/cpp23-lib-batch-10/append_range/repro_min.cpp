#include <string>
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "abc";
  std::vector<char> v{'1','2'};
  s.append_range(std::ranges::subrange(v.begin(), v.end()));
  std::printf("%s\n", s.c_str());
}
