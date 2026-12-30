#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){
  std::vector<int> v{1,2,3};
  auto r = std::views::all(v);
  static_assert(std::is_same_v<decltype(r), std::ranges::ref_view<std::vector<int>>>);
  v.push_back(4);
  int n = 0; for (int x : r) n += x;
  auto o = std::views::all(std::vector<int>{5,6});
  static_assert(std::is_same_v<decltype(o), std::ranges::owning_view<std::vector<int>>>);
  std::printf("%d %d %d\n", n, (int)r.size(), (int)o.size());
}
