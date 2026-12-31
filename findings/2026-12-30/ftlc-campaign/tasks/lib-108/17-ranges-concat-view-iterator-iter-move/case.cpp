#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}; auto v = std::views::concat(a); auto it = v.begin();
  int x = std::ranges::iter_move(it); std::printf("%d\n", x); }
