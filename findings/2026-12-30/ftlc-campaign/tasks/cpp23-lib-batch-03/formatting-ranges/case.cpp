// P2286R8 Formatting Ranges: std::format on ranges
#include <format>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  std::string a = std::format("{}", v);
  std::string b = std::format("{:n}", v);
  std::vector<std::string> s{"x","yz"};
  std::string c = std::format("{}", s);
  printf("a=[%s]\nb=[%s]\nc=[%s]\n", a.c_str(), b.c_str(), c.c_str());
  return 0;
}
