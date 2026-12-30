#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4,5};
  std::ranges::concat_view v(a, b);
  printf("%d %d\n", v.begin()[0], v.begin()[3]); }
