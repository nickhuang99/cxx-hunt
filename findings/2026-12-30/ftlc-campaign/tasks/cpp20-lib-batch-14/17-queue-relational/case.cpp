#include <queue>
#include <cstdio>
// [queue.ops] operator==/!=/</<=/>/>= - compares the underlying container (kept in C++20 by P1614R2)
int main() {
  std::queue<int> a, b;
  a.push(1); a.push(2); a.push(3);
  b.push(1); b.push(2);
  std::printf("%d%d%d%d%d%d\n", (int)(a == b), (int)(a != b), (int)(a < b), (int)(a <= b), (int)(a > b), (int)(a >= b));
  std::printf("%d%d%d%d%d%d\n", (int)(b == a), (int)(b != a), (int)(b < a), (int)(b <= a), (int)(b > a), (int)(b >= a));
  std::queue<int> e1, e2;
  std::printf("%d%d%d%d%d%d\n", (int)(e1 == e2), (int)(e1 != e2), (int)(e1 < e2), (int)(e1 <= e2), (int)(e1 > e2), (int)(e1 >= e2));
  return 0;
}
