#include <set>
#include <cstdio>
// [set.ops] relational operators - C++20 synthesizes < <= > >= != from <=> and == (P1614R2)
int main() {
  std::set<int> a{1, 2, 3}, b{1, 2}, c{1, 2, 3};
  std::printf("%d%d%d%d%d%d\n", (int)(a == c), (int)(a != c), (int)(a < c), (int)(a <= c), (int)(a > c), (int)(a >= c));
  std::printf("%d%d%d%d%d%d\n", (int)(a == b), (int)(a != b), (int)(a < b), (int)(a <= b), (int)(a > b), (int)(a >= b));
  std::printf("%d%d%d%d%d%d\n", (int)(b == a), (int)(b != a), (int)(b < a), (int)(b <= a), (int)(b > a), (int)(b >= a));
  return 0;
}
