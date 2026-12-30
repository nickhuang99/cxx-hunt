#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3};
  auto v = std::views::cache_latest(a);
  int s = 0; for (int x : v) s += x;
  printf("s=%d\n", s); }
