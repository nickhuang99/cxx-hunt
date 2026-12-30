#include <set>
#include <compare>
#include <cstdio>
// [set.ops] operator== / operator<=> - P1614R2 (The Mothership Has Landed)
int main() {
  std::set<int> a{1, 2, 3}, b{1, 2}, c{1, 2, 3};
  auto s1 = a <=> b, s2 = a <=> c;
  bool e = (a == c), n = (a == b);
  // boundary: empty sets
  std::set<int> e1, e2;
  // set::operator<=> is synthesized lexicographically from the key type's <=>
  static_assert(std::is_same_v<decltype(a <=> b), std::strong_ordering>, "strong_ordering for int keys");
  std::printf("%d%d%d%d %d%d%d%d\n",
              (int)(s1 > 0), (int)(s2 == 0), (int)e, (int)n,
              (int)(e1 == e2), (int)((e1 <=> e2) == 0), (int)(b < a), (int)(a > b));
  return 0;
}
