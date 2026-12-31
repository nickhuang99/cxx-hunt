#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}; auto v = std::views::concat(a);
  std::printf("%d %d\n", (int)(v.begin() == v.begin()), (int)(v.begin() < v.end())); }
