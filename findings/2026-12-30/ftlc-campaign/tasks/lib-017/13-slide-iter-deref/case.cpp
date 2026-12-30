// slide_view::iterator::operator* (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/slide_view/iterator/operator_star_.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto sv = std::views::slide(v, 3);
  auto it = sv.begin(); auto w = *it; std::size_t wn = w.size(); int wf = w.front(), wb = w.back();
  ++it; auto w2 = *it;
  printf("%zu %d %d | %d %d\n", wn, wf, wb, (int)w2.front(), (int)w2.back()); return 0; }
