#include <ranges>
#include <cstdio>
int main(){
  auto s = std::views::single(42);
  int n = 0, sum = 0;
  for (int x : s) { ++n; sum += x; }
  std::printf("n=%d sum=%d size=%d\n", n, sum, (int)std::ranges::size(s));
}
