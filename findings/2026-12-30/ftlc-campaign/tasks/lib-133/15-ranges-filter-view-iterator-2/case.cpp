#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  auto f = std::views::filter(v, [](int x){ return x % 3 == 0; });
  std::printf("first=%d", *f.begin());
  auto it = f.begin(); ++it;
  std::printf(" second=%d\n", *it);
}
