#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
  int a[3] = {5, 6, 7};
  std::vector<int> v{1, 2, 3};
  auto cre = std::ranges::crend(a);
  auto crev = std::ranges::crend(v);
  auto crb = std::ranges::crbegin(a);
  int t = std::is_same_v<decltype(cre), std::reverse_iterator<const int*>> &&
          std::is_same_v<decltype(crev), std::vector<int>::const_reverse_iterator>;
  std::printf("%ld %d %d\n", (long)(cre - crb), (int)(crev == v.crend()), t);
  return 0;
}
