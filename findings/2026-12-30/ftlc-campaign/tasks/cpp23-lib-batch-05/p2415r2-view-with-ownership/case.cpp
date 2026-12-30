// P2415R2: view with ownership (views::all on an rvalue range yields owning_view)
#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>
int main(){
  std::vector<int> v{5,4,3};
  auto r = std::views::all(std::move(v));
  static_assert(std::is_same_v<decltype(r), std::ranges::owning_view<std::vector<int>>>);
  static_assert(!std::ranges::borrowed_range<decltype(r)>);
  int s = 0; for (int x : r) s += x;
  auto e = std::views::all(std::vector<int>{1,2,3});
  static_assert(std::is_same_v<decltype(e), std::ranges::owning_view<std::vector<int>>>);
  int t = 0; for (int x : e) t += x;
  auto lv = std::views::all(v);
  static_assert(std::is_same_v<decltype(lv), std::ranges::ref_view<std::vector<int>>>);
  printf("s=%d t=%d\n", s, t);
}
