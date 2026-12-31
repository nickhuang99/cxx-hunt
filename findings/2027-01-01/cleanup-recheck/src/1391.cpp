#include <algorithm>
#include <ranges>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto r = std::ranges::shift_left(v, 2);
  return (int)(r.begin() - v.begin());
}
