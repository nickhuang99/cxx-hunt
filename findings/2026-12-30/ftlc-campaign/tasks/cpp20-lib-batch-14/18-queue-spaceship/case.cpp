#include <queue>
#include <compare>
#include <type_traits>
#include <cstdio>
// [queue.ops] operator<=> - C++20: template<three_way_comparable Container> compare_three_way_result_t<Container> (P1614R2)
int main() {
  std::queue<int> a, b;
  a.push(1); a.push(2); a.push(3);
  b.push(1); b.push(2);
  auto c = a <=> b;
  static_assert(std::is_same_v<decltype(c), std::strong_ordering>, "queue<int> -> strong_ordering");
  std::printf("%d %d %d\n", (int)(c > 0), (int)((b <=> a) < 0), (int)((a <=> a) == 0));
  return 0;
}
