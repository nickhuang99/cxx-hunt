#include <ranges>
#include <cstdio>
#include "probe_noncommon_range.h"
int main() {
  int xs[4]{1, 2, 3, 4};
  FwdRange r{xs, xs + 4};
  auto s = r | std::views::slide(2);
  std::printf("common=%d\n", (int)std::ranges::common_range<decltype(s)>);
}
