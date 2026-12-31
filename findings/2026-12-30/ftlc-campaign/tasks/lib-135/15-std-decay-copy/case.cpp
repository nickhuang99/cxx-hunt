#include <ranges>
#include <string>
#include <type_traits>
#include <cstdio>
int main(){
  int x = 5;
  int& rx = x;
  auto c = std::ranges::decay_copy(rx);
  static_assert(!std::is_reference_v<decltype(c)>);
  c = 9;
  std::printf("x=%d c=%d\n", x, c);
}
