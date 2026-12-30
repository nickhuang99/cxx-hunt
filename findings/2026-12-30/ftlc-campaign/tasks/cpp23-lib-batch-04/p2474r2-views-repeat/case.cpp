#include <ranges>
#include <string>
#include <cstdio>
// P2474R2: views::repeat (value, bound) ; sized when bounded
int main(){
  auto r = std::views::repeat(7, 3);
  std::printf("%d %d ", (int)std::ranges::sized_range<decltype(r)>, (int)r.size());
  for (auto v : r) std::printf("%d", v);
  auto u = std::views::repeat(std::string("ab"), 2);
  for (auto& s : u) std::printf("%s", s.c_str());
  std::printf("\n");
}
