#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto t = std::views::transform(v, [](int x){ return x; });
  auto it = t.begin(); it += 2;
  auto it2 = it + 1;
  std::printf("%d %d %d\n", *it, *it2, (int)(it2 - it));
}
