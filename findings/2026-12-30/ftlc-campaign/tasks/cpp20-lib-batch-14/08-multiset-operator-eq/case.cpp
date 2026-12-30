#include <set>
#include <compare>
#include <cstdio>
// [multiset.ops] operator== / operator<=> - P1614R2 (multiset equality compares counts)
int main() {
  std::multiset<int> a{1, 1, 2}, b{1, 2, 2}, c{1, 2, 1};   // c == a as multiset, not as sequence
  std::printf("%d%d %d %d %d\n", (int)(a == c), (int)(a == b),
              (int)((a <=> b) < 0), (int)((a <=> c) == 0), (int)(b < a));
  static_assert(std::is_same_v<decltype(a <=> b), std::strong_ordering>, "strong_ordering");
  return 0;
}
