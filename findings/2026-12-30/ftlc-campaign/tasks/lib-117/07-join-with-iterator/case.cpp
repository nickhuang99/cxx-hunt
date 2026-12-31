#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){ std::vector<std::string> v{"ab","cd"};
  auto j = std::views::join_with(v, '-');
  std::string s; for (char c : j) s += c;
  std::printf("%s\n", s.c_str()); }
