#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{5,6,7}; auto v = std::views::concat(a); auto it = v.begin();
  std::printf("%d\n", it[2]); }
