#include <ranges>
#include <vector>
#include <cstdio>
#include <string>
int main(){ std::vector<std::string> a{std::string("ab")}, b{std::string("cd")};
  std::ranges::concat_view v(a, b);
  std::string s = std::ranges::iter_move(v.begin());
  printf("[%s]\n", s.c_str()); }
