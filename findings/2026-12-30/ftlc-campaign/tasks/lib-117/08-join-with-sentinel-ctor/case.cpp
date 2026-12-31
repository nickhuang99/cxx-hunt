#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){ std::vector<std::string> v{"mn"};
  auto j = std::views::join_with(v, ',');
  auto s = j.end();
  int n=0; for (auto it = j.begin(); it != s; ++it) ++n;
  std::printf("%d\n", n); }
