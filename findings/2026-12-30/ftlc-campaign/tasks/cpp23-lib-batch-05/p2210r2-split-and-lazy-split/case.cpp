// P2210R2: views::lazy_split and redesigned views::split (forward_range results, const base support)
#include <ranges>
#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "a,,b";
  int n = 0, total = 0;
  for (auto p : std::views::lazy_split(s, ',')) {
    ++n;
    for (char c : p) { (void)c; ++total; }
  }
  auto lazy_const = std::views::lazy_split(std::string_view("a,b"), ',');
  static_assert(std::ranges::forward_range<decltype(lazy_const)>);
  int m = 0;
  for (auto p : std::views::split(s, std::string_view(","))) {
    ++m; total += (int)std::ranges::distance(p);
  }
  printf("lazy=%d split=%d total=%d\n", n, m, total);
}
