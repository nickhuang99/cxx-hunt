#include <array>
#include <compare>
#include <cstdio>
#include <type_traits>
// [array.ops] operator== / operator<=> - C++20 spaceship for std::array (P1614R2)
struct P { int v; bool operator<(const P& o) const { return v < o.v; } bool operator==(const P& o) const { return v == o.v; } };
int main() {
  std::array<int, 3> a{1, 2, 3}, b{1, 2, 4}, c{1, 2, 3};
  std::array<int, 0> z1{}, z2{};                       // boundary: N == 0
  std::array<P, 2> pa{{{1}, {2}}}, pb{{{1}, {3}}};
  static_assert(std::is_same_v<decltype(a <=> b), std::strong_ordering>, "int -> strong");
  static_assert(std::is_same_v<decltype(pa <=> pb), std::weak_ordering>, "P has < only -> weak");
  std::printf("%d%d %d %d %d %d %d%d\n",
              (int)(a == c), (int)(a == b), (int)((a <=> b) < 0), (int)((a <=> c) == 0),
              (int)(pa < pb), (int)((pa <=> pb) < 0), (int)(z1 == z2), (int)((z1 <=> z2) == 0));
  return 0;
}
