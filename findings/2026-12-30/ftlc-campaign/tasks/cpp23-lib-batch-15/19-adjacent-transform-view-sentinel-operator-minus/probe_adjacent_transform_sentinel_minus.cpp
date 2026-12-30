#include <ranges>
#include <cstdio>
#include "probe_noncommon_range.h"
int main() {
  int xs[4]{1, 2, 3, 4};
  NCRange r{xs, xs + 4};
  auto a = r | std::views::adjacent_transform<2>([](int x, int y) { return x + y; });
  std::printf("common=%d distinct=%d\n", (int)std::ranges::common_range<decltype(a)>,
              (int)!std::same_as<std::ranges::sentinel_t<decltype(a)>, std::ranges::iterator_t<decltype(a)>>);
}
