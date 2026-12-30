// P2374R4 / P2540R1 views::cartesian_product
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  auto r = std::views::cartesian_product(std::views::iota(1,3), std::views::iota(0,2));
  for (auto [a,b] : r) printf("(%d,%d) ", a, b); printf("\n");
  printf("sz=%zu\n", (size_t)std::ranges::distance(r));
  std::vector<char> letters{'a','b'};
  for (auto [l, n] : std::views::cartesian_product(letters, std::views::single(7))) printf("%c%d ", l, n); printf("\n");
  return 0;
}
