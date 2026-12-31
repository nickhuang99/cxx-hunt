#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5};
  std::ranges::subrange sr(v.begin() + 1, v.end() - 1);
  int s = 0; for (int x : sr) s += x;
  std::printf("s=%d size=%d\n", s, (int)std::ranges::size(sr));
}
