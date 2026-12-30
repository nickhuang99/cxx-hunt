#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
  int a[3] = {5, 6, 7};
  std::vector<int> v{1, 2, 3};
  auto crb = std::ranges::crbegin(a);
  auto crev = std::ranges::crbegin(v);
  auto cre = std::ranges::crend(v);
  int t = std::is_same_v<decltype(crb), std::reverse_iterator<const int*>> &&
          std::is_same_v<decltype(crev), std::vector<int>::const_reverse_iterator>;
  std::printf("%d %d %d %d\n", *crb, *crev, (int)(cre == v.crend()), t);
  return 0;
}
