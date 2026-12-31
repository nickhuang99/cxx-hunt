#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3,4}; auto v = std::views::take_while(a, [](int x){ return x < 3; });
  int s = 0; for (int x : v) s += x; std::printf("%d\n", s); }
