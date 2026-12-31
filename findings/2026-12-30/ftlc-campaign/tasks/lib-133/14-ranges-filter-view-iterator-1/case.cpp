#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto f = std::views::filter(v, [](int x){ return x > 2; });
  auto it = f.begin();
  *it = 30;
  std::printf("%d %d\n", *it, v[2]);
}
