// slide_view::iterator::operator[] (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/slide_view/iterator/operator_at.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto sv = std::views::slide(v, 3);
  auto it = sv.begin(); auto w = it[1];
  printf("%zu %d %d\n", w.size(), w.front(), w.back()); return 0; }
