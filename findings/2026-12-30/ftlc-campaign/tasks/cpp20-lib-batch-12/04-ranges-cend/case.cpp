#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
  int a[4] = {1, 2, 3, 4};
  std::vector<int> v{5, 6, 7};
  auto ce = std::ranges::cend(a);
  auto cev = std::ranges::cend(v);
  auto ceb = std::ranges::cbegin(a);
  int t = std::is_same_v<decltype(ce), const int*> &&
          std::is_same_v<decltype(cev), std::vector<int>::const_iterator>;
  std::printf("%ld %d %d %d\n", (long)(ce - ceb), (int)(cev == v.cend()), t,
              (int)std::ranges::empty(v));
  return 0;
}
