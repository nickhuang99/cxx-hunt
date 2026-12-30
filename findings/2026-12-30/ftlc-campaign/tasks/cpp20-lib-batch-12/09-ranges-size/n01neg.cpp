// negative probe: ranges::size on an array of unknown bound is ill-formed ([range.prim.size])
#include <ranges>
extern int unbounded[];
int main() {
  auto n = std::ranges::size(unbounded);
  (void)n;
  return 0;
}
