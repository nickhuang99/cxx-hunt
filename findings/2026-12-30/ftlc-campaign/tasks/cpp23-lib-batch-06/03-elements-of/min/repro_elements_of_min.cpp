// minimal: std::ranges::elements_of as a type is rejected by ftlc
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2, 3};
  std::ranges::elements_of<std::vector<int>&> e{v};
  std::printf("%zu\n", e.range.size());
  return 0;
}
