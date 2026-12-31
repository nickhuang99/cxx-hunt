#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto r = std::views::all(v);
  std::printf("%d %d\n", (int)r.size(), *r.begin());
  return 0;
}
