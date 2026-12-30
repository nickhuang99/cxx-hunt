#include <ranges>
#include <vector>
#include <cstdio>
#include <cstddef>
// P2542R8: views::concat
int main() {
  std::vector<int> a{1, 2}, b{}, c{4, 5, 6};
  auto vw = std::views::concat(a, b, c);
  printf("%ld:", (long)std::ranges::distance(vw));
  for (int x : vw) printf(" %d", x);
  printf("\n");
  auto it = vw.begin(); it += 3;                 // random access across subranges
  printf("%d %ld\n", *it, (long)(vw.end() - it));
  // boundary: single view / all-empty
  std::vector<int> e;
  auto v2 = std::views::concat(e, a);
  printf("%ld\n", (long)std::ranges::distance(v2));
  return 0;
}
