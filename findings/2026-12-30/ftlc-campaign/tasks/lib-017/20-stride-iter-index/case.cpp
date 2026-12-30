// stride_view::iterator::operator[] (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view/iterator/operator_at.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{2,4,6,8,10,12}; auto sv = std::views::stride(v, 2);
  auto it = sv.begin();
  printf("%d %d %d\n", it[0], it[1], it[2]); return 0; }
