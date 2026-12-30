#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,10,4};
  auto t = v | std::views::take_while([](int x){ return x < 5; });
  int s = 0; for (int x : t) s += x;
  printf("%d\n", s); }
