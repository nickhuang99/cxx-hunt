// P2432R1: ranges::istream_view is an alias template + views::istream customization point object
#include <ranges>
#include <sstream>
#include <cstdio>
#include <type_traits>
int main(){
  std::istringstream is("1 2 3");
  std::ranges::istream_view<int> r(is);
  static_assert(std::is_same_v<decltype(r), std::ranges::basic_istream_view<int, char>>);
  int s = 0; for (int x : r) s += x;
  std::istringstream i2("7 8");
  auto v = std::views::istream<int>(i2);
  int t = 0; for (int x : v) t += x;
  printf("s=%d t=%d\n", s, t);
}
