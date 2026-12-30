#include <ranges>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 3};
  auto e = std::views::enumerate(v);
  auto it = e.begin();
  return *it.base() - 1;
}
