#include <concepts>
#include <bit>
#include <span>
#include <string_view>
#include <optional>
#include <cstdio>
int main(){
  static_assert(std::integral<int>);
  unsigned x = 8u;
  std::optional<int> o = 5;
  std::string_view sv = "abc";
  std::span<const char> sp(sv);
  printf("%zu %d %d\n", sp.size(), (int)o.value_or(0), (int)std::countr_zero(x));
}
