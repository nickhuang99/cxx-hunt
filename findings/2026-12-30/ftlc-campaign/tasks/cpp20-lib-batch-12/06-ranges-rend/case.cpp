#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
  int a[3] = {7, 8, 9};
  std::vector<int> v{1, 2, 3, 4};
  auto re = std::ranges::rend(a);
  auto rev = std::ranges::rend(v);
  auto rb = std::ranges::rbegin(a);
  int t = std::is_same_v<decltype(re), std::reverse_iterator<int*>>;
  std::printf("%d %d %d %d\n", (int)(re == rb), (int)(rev == v.rend()),
              (int)(*re.base() == *a), t);
  return 0;
}
