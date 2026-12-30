// cpp23-lib-batch-19 / iter_move (cartesian_product_view::iterator)
// page: ranges/cartesian product view/iterator/iter move | C++23 | paper: P2374R4/P2540R1
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
#include <tuple>
#include <type_traits>
int main(){
  std::vector<std::string> a{"aa","bb"};
  std::vector<int> b{1,2};
  auto cp = std::views::cartesian_product(a, b);
  using It = std::ranges::iterator_t<decltype(cp)>;
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(std::declval<It&>())), std::tuple<std::string&&, int&&>>);
  auto it = cp.begin();
  auto t = std::ranges::iter_move(it);
  std::printf("moved=%s,%d orig_empty=%d\n", std::get<0>(t).c_str(), std::get<1>(t), (int)a[0].empty());
  // iter_move does not modify iterator position
  std::printf("still=%s\n", std::get<0>(*it).c_str());
  return 0;
}
