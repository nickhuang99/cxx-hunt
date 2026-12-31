#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}; auto v = std::views::concat(a); auto it = v.begin() + 2;
  std::printf("%d %d\n", *it, (int)(it - v.begin())); }
