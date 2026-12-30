// stride_view::iterator::operator* (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view/iterator/operator_star_.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{2,4,6,8,10}; auto sv = std::views::stride(v, 2);
  auto it = sv.begin(); int a = *it; ++it; int b = *it;
  printf("%d %d %d\n", a, b, *sv.begin()); return 0; }
