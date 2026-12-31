#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto t = std::views::transform(v, [](int x){ return x + 10; });
  auto it = t.begin();
  int a = *it; ++it;
  std::printf("%d %d\n", a, *it);
}
