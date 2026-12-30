// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3};
  auto v = std::views::cache_latest(a);
  auto it = v.begin(); int x = *it; ++it; int y = *it;
  printf("%d %d\n", x, y); }
