// P3136R1 (DR20) Algorithm function objects — std::ranges algorithm CPOs and std algorithm function objects
#include <algorithm>
#include <ranges>
#include <vector>
#include <type_traits>
#include <cstdio>
int main() {
  std::vector<int> v{3, 1, 2};
  std::ranges::sort(v);
  auto it = std::ranges::find(v, 1);
  std::ranges::swap(v[0], v[1]);
  std::printf("%d %d %d %d %d\n", v[0], (int)(it - v.begin()),
              (int)std::is_class_v<decltype(std::ranges::find)>,
              (int)std::is_class_v<decltype(std::ranges::sort)>,
              (int)std::is_object_v<decltype(std::ranges::find)>);
}
