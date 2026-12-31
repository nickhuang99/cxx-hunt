#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto t = std::views::transform(v, [](int x){ return x; });
  std::printf("dist=%d\n", (int)(t.end() - t.begin()));
}
