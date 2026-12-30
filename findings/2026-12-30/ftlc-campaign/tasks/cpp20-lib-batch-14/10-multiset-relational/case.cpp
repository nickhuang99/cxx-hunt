#include <set>
#include <cstdio>
// [multiset.ops] relational operators - C++20 synthesized from <=> and == (P1614R2)
int main() {
  std::multiset<int> a{1, 1, 2}, b{1, 2, 2};
  std::printf("%d%d%d%d%d%d\n", (int)(a == b), (int)(a != b), (int)(a < b), (int)(a <= b), (int)(a > b), (int)(a >= b));
  std::printf("%d%d%d%d%d%d\n", (int)(b == a), (int)(b != a), (int)(b < a), (int)(b <= a), (int)(b > a), (int)(b >= a));
  std::multiset<int> e1, e2;
  std::printf("%d%d%d%d%d%d\n", (int)(e1 == e2), (int)(e1 != e2), (int)(e1 < e2), (int)(e1 <= e2), (int)(e1 > e2), (int)(e1 >= e2));
  return 0;
}
