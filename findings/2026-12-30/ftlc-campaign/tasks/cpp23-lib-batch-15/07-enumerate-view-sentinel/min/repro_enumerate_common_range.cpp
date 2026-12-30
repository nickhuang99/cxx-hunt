#include <ranges>
#include <forward_list>
#include <cstdio>
int main() {
  std::forward_list<int> fl{1, 2, 3, 4};
  auto f = fl | std::views::filter([](int x) { return x > 0; });
  auto e = std::views::enumerate(f);
  std::printf("common=%d\n", (int)std::ranges::common_range<decltype(e)>);
}
