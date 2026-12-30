#include <ranges>
#include <vector>
#include <iterator>
#include <iostream>
// stride_view<V>::stride() member and views::stride adaptor (C++23).
int main() {
  auto source = std::views::iota(1, 10);
  for (int k : std::views::iota(1, 6)) {
    auto sv = std::views::stride(source, k);
    std::cout << "s" << sv.stride() << ":";
    for (int x : sv) std::cout << ' ' << x;
    std::cout << " sz=" << sv.size();
  }
  std::cout << '\n';
  std::vector<int> v{1, 2, 3, 4, 5, 6, 7};
  auto s3 = v | std::views::stride(3);
  static_assert(std::ranges::sized_range<decltype(s3)>);
  static_assert(std::ranges::random_access_range<decltype(s3)>);
  std::cout << "stride=" << s3.stride() << " n=" << std::ranges::distance(s3) << ' ' << s3[1] << ' '
            << *std::prev(s3.end()) << '\n';
  // stride greater than length -> one element; stride==1 identity
  std::cout << std::ranges::distance(std::views::stride(source, 100)) << ' '
            << std::ranges::distance(std::views::stride(source, 1)) << '\n';
  std::cout << std::ranges::distance(s3.base()) << '\n';
}
