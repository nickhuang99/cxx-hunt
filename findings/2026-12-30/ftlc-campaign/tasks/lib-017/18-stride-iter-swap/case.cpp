// stride_view::iterator iter_swap (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view/iterator/iter_swap.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto sv = std::views::stride(v, 2);
  auto a = sv.begin(); auto b = a; ++b;
  std::ranges::iter_swap(a, b);
  printf("%d %d %d %d\n", v[0], v[1], v[2], v[3]); return 0; }
