#include <array>
#include <cstdio>
// [array.ops] relational operators - C++20 synthesized from <=> (P1614R2)
int main() {
  std::array<int, 2> a{1, 2}, b{1, 3}, c{1, 2};
  std::printf("%d%d%d%d%d%d\n", (int)(a == c), (int)(a != c), (int)(a < c), (int)(a <= c), (int)(a > c), (int)(a >= c));
  std::printf("%d%d%d%d%d%d\n", (int)(a == b), (int)(a != b), (int)(a < b), (int)(a <= b), (int)(a > b), (int)(a >= b));
  std::printf("%d%d%d%d%d%d\n", (int)(b == a), (int)(b != a), (int)(b < a), (int)(b <= a), (int)(b > a), (int)(b >= a));
  return 0;
}
