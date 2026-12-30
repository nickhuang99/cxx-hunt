#include <vector>
#include <compare>
#include <cstdio>
#include <type_traits>
// [vector.ops] operator== / operator<=> - P1614R2 (C++20 constexpr + spaceship)
struct W { int v; bool operator<(const W& o) const { return v < o.v; } bool operator==(const W& o) const { return v == o.v; } };
int main() {
  std::vector<int> a{1, 2, 3}, b{1, 2, 4}, c{1, 2, 3};
  std::vector<int> empty1, empty2;
  std::vector<W> wa{{1}}, wb{{2}};
  static_assert(std::is_same_v<decltype(a <=> b), std::strong_ordering>, "int -> strong");
  static_assert(std::is_same_v<decltype(wa <=> wb), std::weak_ordering>, "W with < only -> weak");
  // constexpr in C++20 (P1004R2 constexpr vector)
  constexpr bool ce = [] { std::vector<int> v{1, 2}; return (v == std::vector<int>{1, 2}) && (v <=> std::vector<int>{1, 3}) < 0; }();
  static_assert(ce, "vector comparison is constexpr in C++20");
  std::printf("%d%d %d %d %d%d %d\n",
              (int)(a == c), (int)(a == b), (int)((a <=> b) < 0), (int)((a <=> c) == 0),
              (int)(empty1 == empty2), (int)((empty1 <=> empty2) == 0), (int)ce);
  return 0;
}
