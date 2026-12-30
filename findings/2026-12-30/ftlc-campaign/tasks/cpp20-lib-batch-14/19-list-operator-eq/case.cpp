#include <list>
#include <compare>
#include <cstdio>
#include <type_traits>
// [list.ops] operator== / operator<=> - P1614R2
int main() {
  std::list<int> a{1, 2, 3}, b{1, 2, 4}, c{1, 2, 3};
  static_assert(std::is_same_v<decltype(a <=> b), std::strong_ordering>, "int keys -> strong");
  std::printf("%d%d %d %d %d %d\n",
              (int)(a == c), (int)(a == b), (int)((a <=> b) < 0), (int)((a <=> c) == 0), (int)(a < b), (int)(b > a));
  return 0;
}
