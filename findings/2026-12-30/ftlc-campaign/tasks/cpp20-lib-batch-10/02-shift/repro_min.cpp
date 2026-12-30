// Minimal repro: std::ranges::shift_left / shift_right (C++23) accepted by ftlc at -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto r = std::ranges::shift_left(v, 2);
  return (int)(r.begin() - v.begin());
}
