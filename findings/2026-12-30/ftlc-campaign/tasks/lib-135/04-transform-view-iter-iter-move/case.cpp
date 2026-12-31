#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{5,6};
  auto t = std::views::transform(v, [](int x){ return x * 3; });
  auto it = t.begin();
  std::printf("%d %d\n", *it, std::ranges::iter_move(it));
}
