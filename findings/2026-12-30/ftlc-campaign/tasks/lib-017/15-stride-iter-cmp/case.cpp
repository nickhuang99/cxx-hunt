// stride_view::iterator::operator cmp (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view/iterator/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5,6}; auto sv = std::views::stride(v, 2);
  auto b = sv.begin(); auto e = sv.end(); int n = 0, sum = 0;
  for (auto it = b; it != e; ++it) { ++n; sum += *it; }
  printf("%d %d %d %d\n", n, sum, (int)(b == sv.begin()), (int)(b != e)); return 0; }
