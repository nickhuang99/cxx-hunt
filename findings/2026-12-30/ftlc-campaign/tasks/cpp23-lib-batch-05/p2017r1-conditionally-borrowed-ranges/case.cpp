// P2017R1: conditionally borrowed ranges (reverse/take/drop/common/elements borrowed iff base borrowed)
#include <ranges>
#include <string_view>
#include <vector>
#include <cstdio>
int main(){
  std::string_view sv = "abcdef";
  auto rev = sv | std::views::reverse;
  auto tk  = sv | std::views::take(3);
  auto dr  = sv | std::views::drop(1);
  auto cm  = sv | std::views::common;
  static_assert(std::ranges::borrowed_range<decltype(rev)>);
  static_assert(std::ranges::borrowed_range<decltype(tk)>);
  static_assert(std::ranges::borrowed_range<decltype(dr)>);
  static_assert(std::ranges::borrowed_range<decltype(cm)>);
  std::vector<int> v{1,2,3};
  auto rv = v | std::views::reverse;
  static_assert(std::ranges::borrowed_range<decltype(rv)>); // lvalue ref base is borrowed
  auto ow = std::views::all(std::vector<int>{1,2,3}) | std::views::reverse;
  static_assert(!std::ranges::borrowed_range<decltype(ow)>); // owning base is not borrowed
  auto it = std::ranges::find_if(rev, [](char c){ return c == 'c'; });
  printf("it=%c own=%d\n", *it, (int)std::ranges::borrowed_range<decltype(ow)>);
}
