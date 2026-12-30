// negative probe: ranges::data on an rvalue non-borrowed range (std::vector) is ill-formed
// ([range.access.data]: rvalue argument requires enable_borrowed_range)
#include <ranges>
#include <vector>
int main() {
  auto p = std::ranges::data(std::vector<int>{1, 2});
  (void)p;
  return 0;
}
