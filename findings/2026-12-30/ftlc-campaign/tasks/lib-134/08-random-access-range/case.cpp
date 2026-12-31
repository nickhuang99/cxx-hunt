#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{4,5,6};
  static_assert(std::ranges::random_access_range<decltype(v)>);
  auto d = std::views::drop(v, 1);
  std::printf("d0=%d ra=%d sz=%d\n", *d.begin(), (int)std::ranges::random_access_range<decltype(d)>,
              (int)std::ranges::size(d));
}
