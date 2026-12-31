#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3}; auto v = std::views::concat(a, b);
  int s = 0; for (int x : v) s += x; std::printf("%d\n", s); }
