#include <vector>
#include <cstdio>
// [vector.ops] relational operators - C++20 synthesized from <=> and == (P1614R2)
int main() {
  std::vector<int> a{1, 2}, b{1, 2, 3};
  std::printf("%d%d%d%d%d%d\n", (int)(a == b), (int)(a != b), (int)(a < b), (int)(a <= b), (int)(a > b), (int)(a >= b));
  std::printf("%d%d%d%d%d%d\n", (int)(b == a), (int)(b != a), (int)(b < a), (int)(b <= a), (int)(b > a), (int)(b >= a));
  std::vector<int> c{1, 2};
  std::printf("%d%d%d%d%d%d\n", (int)(a == c), (int)(a != c), (int)(a < c), (int)(a <= c), (int)(a > c), (int)(a >= c));
  return 0;
}
