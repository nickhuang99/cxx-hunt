#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  auto evens = std::views::filter(v, [](int x){ return x % 2 == 0; });
  static_assert(std::ranges::input_range<decltype(evens)>);
  int n = 0, s = 0; for (int x : evens) { ++n; s += x; }
  std::printf("%d %d %d\n", n, s, (int)evens.base().size());
  auto gt = std::views::filter(v, [](int x){ return x > 4; });
  int c = 0; for (int x : gt) ++c;
  std::printf("%d\n", c);
}
