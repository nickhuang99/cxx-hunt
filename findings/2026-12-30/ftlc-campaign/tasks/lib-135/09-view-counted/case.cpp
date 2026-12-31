#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  auto c = std::views::counted(v.begin() + 1, 3);
  int s = 0; for (int x : c) s += x;
  std::printf("s=%d size=%d\n", s, (int)std::ranges::size(c));
}
