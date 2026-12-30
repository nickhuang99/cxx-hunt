// minimal: join_with result does not model ranges::view in ftlc
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<std::vector<int>> vv{{1, 2}, {3}};
  auto j = vv | std::views::join_with(0);
  std::printf("view=%d\n", (int)std::ranges::view<decltype(j)>);
  return 0;
}
