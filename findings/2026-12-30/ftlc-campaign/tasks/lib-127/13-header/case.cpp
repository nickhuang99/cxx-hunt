#include <concepts>
#include <compare>
#include <numbers>
#include <span>
#include <bit>
#include <optional>
#include <variant>
#include <string_view>
#include <cstdio>
int main(){
  int a[2] = {1,2};
  std::span<int> s(a);
  std::optional<int> o = 1;
  std::printf("%zu %d %d\n", s.size(), o ? *o : 0, (int)(std::numbers::pi > 3.0));
  return 0;
}
